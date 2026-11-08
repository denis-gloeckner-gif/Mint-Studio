#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include <iostream>
class PluginWindow : public juce::DocumentWindow
{
public:
    PluginWindow(juce::AudioProcessorEditor* editor)
        : DocumentWindow("VST3 Instrument",
                         juce::Colour(0xff171a21),
                         allButtons)
    {
        setUsingNativeTitleBar(true);
        setContentOwned(editor, true);
        centreWithSize(getWidth(), getHeight());
        setVisible(true);
    }

    void closeButtonPressed() override
    {
        setVisible(false);
    }

};

class MintStudio : public juce::AudioAppComponent
{
public:
    MintStudio()
        : keyboard(midiState,
          juce::MidiKeyboardComponent::horizontalKeyboard)
    {
        title.setText("MintStudio", juce::dontSendNotification);
        title.setFont(juce::Font(32.0f, juce::Font::bold));
        title.setColour(juce::Label::textColourId,
                        juce::Colours::white);
        addAndMakeVisible(title);

        info.setText("Linux DAW | VST3 | MIDI",
                     juce::dontSendNotification);
        info.setColour(juce::Label::textColourId,
                       juce::Colours::lightgrey);
        addAndMakeVisible(info);

        addAndMakeVisible(loadButton);
        loadButton.setButtonText("VST3 Instrument laden");
        loadButton.onClick = [this] { loadPlugin(); };

        addAndMakeVisible(keyboard);
        keyboard.setAvailableRange(36, 96);

        addAndMakeVisible(status);
        status.setText("MintStudio ist bereit",
                       juce::dontSendNotification);
        status.setColour(juce::Label::textColourId,
                         juce::Colours::lightgreen);

        addAndMakeVisible(volume);
        volume.setRange(0.0, 1.0, 0.01);
        volume.setValue(0.8);
        volume.onValueChange = [this] {
            gain.store((float) volume.getValue());
        };

                formats.addDefaultFormats();

        setSize(950, 560);
        setAudioChannels(0, 2);
    }

    ~MintStudio() override
    {
        shutdownAudio();

        const juce::ScopedLock lock(pluginLock);

        pluginWindow.reset();

        if (plugin)
            plugin->releaseResources();

        plugin.reset();
    }

    void prepareToPlay(int samples, double rate) override
{
    sampleRate = rate;
    blockSize = samples;

    const juce::ScopedLock lock(pluginLock);
    if (plugin)
        plugin->prepareToPlay(rate, samples);
}

void releaseResources() override
{
    const juce::ScopedLock lock(pluginLock);
    if (plugin)
        plugin->releaseResources();
}

    void getNextAudioBlock(
        const juce::AudioSourceChannelInfo& info) override
    {
        info.clearActiveBufferRegion();

        juce::AudioBuffer<float> buffer(
            info.buffer->getArrayOfWritePointers(),
            info.buffer->getNumChannels(),
            info.startSample,
            info.numSamples
        );

        juce::MidiBuffer midi;
        midiState.processNextMidiBuffer(
            midi, 0, info.numSamples, true
        );

        const juce::ScopedLock lock(pluginLock);

        if (plugin)
        {
            plugin->processBlock(buffer, midi);

            for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
                buffer.applyGain(ch, 0, buffer.getNumSamples(),
                                 gain.load());
        }
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xff171a21));
        g.setColour(juce::Colour(0xff252c38));
        g.fillRoundedRectangle(
            getLocalBounds().reduced(20).toFloat(), 12.0f
        );
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced(40);

        title.setBounds(area.removeFromTop(48));
        info.setBounds(area.removeFromTop(30));

        area.removeFromTop(20);
        loadButton.setBounds(area.removeFromTop(42)
                                  .removeFromLeft(260));

        area.removeFromTop(15);
        status.setBounds(area.removeFromTop(30));

        area.removeFromTop(20);
        volume.setBounds(area.removeFromTop(35)
                              .removeFromLeft(300));

        area.removeFromTop(45);
        keyboard.setBounds(area.removeFromTop(110));
    }

private:
    juce::Label title, info, status;
    juce::TextButton loadButton;
    juce::Slider volume;

    juce::MidiKeyboardState midiState;
    juce::MidiKeyboardComponent keyboard;

    juce::AudioPluginFormatManager formats;
    std::unique_ptr<juce::AudioPluginInstance> plugin;
    std::unique_ptr<PluginWindow> pluginWindow;
    juce::CriticalSection pluginLock;

    std::atomic<float> gain { 0.8f };
    double sampleRate = 44100.0;
    int blockSize = 512;


    void loadPlugin()
    {
        auto chooser = std::make_shared<juce::FileChooser>(
            "VST3 Plugin-Ordner auswählen",
            juce::File::getSpecialLocation(
                juce::File::userHomeDirectory
            )
        );

        chooser->launchAsync(
            juce::FileBrowserComponent::canSelectDirectories,
            [this, chooser](const juce::FileChooser& fc)
            {
                auto file = fc.getResult();

                if (!file.isDirectory())
                {
                    status.setText("Kein Plugin-Ordner ausgewählt",
                                   juce::dontSendNotification);
                    return;
                }

                juce::OwnedArray<juce::PluginDescription> descriptions;

                for (int i = 0; i < formats.getNumFormats(); ++i)
                {
                    auto* format = formats.getFormat(i);

                    if (format->getName().containsIgnoreCase("VST3"))
                        format->findAllTypesForFile(
                            descriptions, file.getFullPathName()
                        );
                }

                if (descriptions.isEmpty())
                {
                    status.setText("Kein VST3 Plugin gefunden",
                                   juce::dontSendNotification);
                    return;
                }

                juce::String error;

                auto instance = formats.createPluginInstance(
                    *descriptions[0], sampleRate, blockSize, error
                );

                if (!instance)
                {
                    status.setText("Plugin-Fehler: " + error,
                                   juce::dontSendNotification);
                    return;
                }

                {
    const juce::ScopedLock lock(pluginLock);

    // Altes Plugin-Fenster zuerst schließen
    pluginWindow.reset();

    // Altes Plugin freigeben
    if (plugin)
        plugin->releaseResources();

    plugin = std::move(instance);
    plugin->prepareToPlay(sampleRate, blockSize);
std::cout << "Plugin: " << plugin->getName() << std::endl;
std::cout << "MIDI Eingang: "
          << (plugin->acceptsMidi() ? "Ja" : "Nein") << std::endl;
std::cout << "MIDI Ausgang: "
          << (plugin->producesMidi() ? "Ja" : "Nein") << std::endl;
std::cout << "Audio Ausgänge: "
          << plugin->getTotalNumOutputChannels() << std::endl;
    // Plugin-Oberfläche öffnen
    if (plugin->hasEditor())
    {
        auto* editor = plugin->createEditor();

        if (editor != nullptr)
            pluginWindow = std::make_unique<PluginWindow>(editor);
    }
}
                    

                status.setText(
                    "VST3 geladen: " + descriptions[0]->name,
                    juce::dontSendNotification
                );
            }
        );
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MintStudio)
};

class MainWindow : public juce::DocumentWindow
{
public:
    MainWindow()
        : DocumentWindow("MintStudio",
                         juce::Colour(0xff171a21),
                         allButtons)
    {
        setUsingNativeTitleBar(true);
        setContentOwned(new MintStudio(), true);       
        centreWithSize(950, 560);
        setVisible(true);
    }

    void closeButtonPressed() override
    {
        juce::JUCEApplication::getInstance()->systemRequestedQuit();
    }
};

class Application : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override
    {
        return "MintStudio";
    }

    const juce::String getApplicationVersion() override
    {
        return "0.1.0";
    }

    void initialise(const juce::String&) override
    {
        window = std::make_unique<MainWindow>();
    }

    void shutdown() override
    {
        window.reset();
    }

private:
    std::unique_ptr<MainWindow> window;
};

START_JUCE_APPLICATION(Application)
