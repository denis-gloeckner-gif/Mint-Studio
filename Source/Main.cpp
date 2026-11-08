
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include <array>
#include <atomic>
#include <memory>

class PluginWindow : public juce::DocumentWindow
{
public:
    explicit PluginWindow(juce::AudioProcessorEditor* editor)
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
        setLookAndFeel(&lookAndFeel);

        title.setText("MintStudio", juce::dontSendNotification);
        title.setFont(juce::Font(30.0f, juce::Font::bold));
        title.setColour(juce::Label::textColourId,
                        juce::Colour(0xff79dca5));
        addAndMakeVisible(title);

        info.setText("DIGITAL AUDIO WORKSTATION | VERSION 0.2",
                     juce::dontSendNotification);
        info.setColour(juce::Label::textColourId,
                       juce::Colours::lightgrey);
        addAndMakeVisible(info);

        playButton.setButtonText("PLAY");
        playButton.setColour(
            juce::TextButton::buttonColourId,
            juce::Colour(0xff267c57));
        playButton.onClick = [this]
        {
            resetSequence.store(true);
            playing.store(true);
            status.setText("Sequencer läuft",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(playButton);

        stopButton.setButtonText("STOP");
        stopButton.onClick = [this]
        {
            playing.store(false);
            status.setText("Sequencer gestoppt",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(stopButton);

        bpmLabel.setText("BPM", juce::dontSendNotification);
        bpmLabel.setColour(juce::Label::textColourId,
                           juce::Colours::white);
        addAndMakeVisible(bpmLabel);

        bpmSlider.setRange(60.0, 200.0, 1.0);
        bpmSlider.setValue(140.0);
        bpmSlider.setTextBoxStyle(
            juce::Slider::TextBoxRight, false, 65, 28);
        bpmSlider.onValueChange = [this]
        {
            bpm.store(bpmSlider.getValue());
        };
        addAndMakeVisible(bpmSlider);

        loadButton.setButtonText("VST3 LADEN");
        loadButton.onClick = [this] { loadPlugin(); };
        addAndMakeVisible(loadButton);

        status.setText("MintStudio bereit",
                       juce::dontSendNotification);
        status.setColour(juce::Label::textColourId,
                         juce::Colour(0xff79dca5));
        addAndMakeVisible(status);

        rackTitle.setText("CHANNEL RACK",
                          juce::dontSendNotification);
        rackTitle.setFont(juce::Font(20.0f, juce::Font::bold));
        rackTitle.setColour(juce::Label::textColourId,
                            juce::Colours::white);
        addAndMakeVisible(rackTitle);

        const juce::String names[] {
            "KICK", "CLAP", "HI-HAT", "SNARE"
        };

        const juce::Colour colours[] {
            juce::Colour(0xff43a77b),
            juce::Colour(0xff9470ca),
            juce::Colour(0xffc39443),
            juce::Colour(0xff548bc7)
        };

        for (int row = 0; row < 4; ++row)
        {
            for (auto& step : steps[row]) step.store(false);

            channelLabels[row].setText(
                names[row], juce::dontSendNotification);
            channelLabels[row].setColour(
                juce::Label::textColourId,
                juce::Colours::white);
            addAndMakeVisible(channelLabels[row]);

            for (int col = 0; col < 16; ++col)
            {
                auto button = std::make_unique<juce::TextButton>(
                    juce::String(col + 1));

                button->setClickingTogglesState(true);
                button->setColour(
                    juce::TextButton::buttonOnColourId,
                    colours[row]);
                button->setColour(
                    juce::TextButton::buttonColourId,
                    juce::Colour(0xff343e4d));

                button->onClick = [this, row, col]
                {
                    steps[row][col].store(
                        stepButtons[row][col]->getToggleState());
                };

                addAndMakeVisible(*button);
                stepButtons[row][col] = std::move(button);
            }
        }

        // Start-Pattern
        for (int i : { 0, 4, 8, 12 })
            setStep(0, i, true);

        for (int i : { 4, 12 })
            setStep(1, i, true);

        for (int i : { 2, 6, 10, 14 })
            setStep(2, i, true);

        for (int i : { 4, 12 })
            setStep(3, i, true);

        volume.setRange(0.0, 1.0, 0.01);
        volume.setValue(0.8);
        volume.onValueChange = [this]
        {
            gain.store((float) volume.getValue());
        };
        addAndMakeVisible(volume);

        keyboard.setAvailableRange(36, 96);
        addAndMakeVisible(keyboard);

        formats.addDefaultFormats();

        setSize(1250, 850);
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
        setLookAndFeel(nullptr);
    }

    void prepareToPlay(int samples, double rate) override
    {
        sampleRate = rate;
        blockSize = samples;
        audioClock.store(0);
        resetSequence.store(true);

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
            info.numSamples);

        juce::MidiBuffer midi;

        midiState.processNextMidiBuffer(
            midi, 0, info.numSamples, true);

        const int64_t blockStart = audioClock.load();
        const int64_t blockEnd = blockStart + info.numSamples;

        if (resetSequence.exchange(false))
        {
            currentStep = 0;
            nextStepSample = blockStart;

            for (auto& noteOff : pendingNoteOff)
                noteOff = -1;
        }

        if (playing.load() && sampleRate > 0.0)
        {
            const double stepLength =
                sampleRate * 60.0 / bpm.load() / 4.0;

            for (int row = 0; row < 4; ++row)
            {
                if (pendingNoteOff[row] >= blockStart
                    && pendingNoteOff[row] < blockEnd)
                {
                    midi.addEvent(
                        juce::MidiMessage::noteOff(
                            1, drumNotes[row]),
                        (int)(pendingNoteOff[row] - blockStart));

                    pendingNoteOff[row] = -1;
                }
            }

            while (nextStepSample < blockEnd)
            {
                const int offset =
                    (int)(nextStepSample - blockStart);

                for (int row = 0; row < 4; ++row)
                {
                    if (steps[row][currentStep].load())
                    {
                        midi.addEvent(
                            juce::MidiMessage::noteOn(
                                1, drumNotes[row],
                                (juce::uint8)100),
                            offset);

                        pendingNoteOff[row] =
                            nextStepSample +
                            (int64_t)(stepLength * 0.45);
                    }
                }

                currentStep = (currentStep + 1) % 16;
                nextStepSample += (int64_t)stepLength;
            }
        }
        else if (!playing.load())
        {
            for (int row = 0; row < 4; ++row)
            {
                if (pendingNoteOff[row] >= 0)
                {
                    midi.addEvent(
                        juce::MidiMessage::noteOff(
                            1, drumNotes[row]), 0);
                    pendingNoteOff[row] = -1;
                }
            }
        }

        audioClock.store(blockEnd);

        const juce::ScopedLock lock(pluginLock);

        if (plugin)
        {
            plugin->processBlock(buffer, midi);

            for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
                buffer.applyGain(
                    ch, 0, buffer.getNumSamples(), gain.load());
        }
    }


    void paint(juce::Graphics& g) override
    {
        const auto bg = juce::Colour(0xff171a21);
        const auto panel = juce::Colour(0xff252c38);
        const auto border = juce::Colour(0xff394352);
        const auto green = juce::Colour(0xff43a77b);

        g.fillAll(bg);

        auto bounds = getLocalBounds().reduced(15);

        g.setColour(panel);
        g.fillRoundedRectangle(bounds.toFloat(), 10.0f);

        // Hintergrund und Trennlinien
        g.setColour(border);
        g.drawHorizontalLine(82, 25.0f, getWidth() - 25.0f);

        // Playlist
        const int playlistY = 555;
        const int playlistHeight = 115;

        g.setColour(juce::Colour(0xff202733));
        g.fillRoundedRectangle(
            25.0f, (float) playlistY,
            (float) getWidth() - 50.0f,
            (float) playlistHeight, 8.0f);

        g.setColour(green);
        g.setFont(juce::Font(17.0f, juce::Font::bold));
        g.drawText("PLAYLIST / ARRANGEMENT",
                   40, playlistY + 8,
                   300, 25, juce::Justification::left);

        const int labelWidth = 85;
        const int gridX = 40 + labelWidth;
        const int gridWidth = getWidth() - gridX - 45;
        const int blockWidth = gridWidth / 8;

        for (int row = 0; row < 3; ++row)
        {
            const int y = playlistY + 40 + row * 22;

            g.setColour(juce::Colours::lightgrey);
            g.setFont(12.0f);
            g.drawText("Track " + juce::String(row + 1),
                       40, y, labelWidth - 5, 18,
                       juce::Justification::left);

            g.setColour(border);
            g.drawHorizontalLine(y + 18, gridX,
                                 (float) getWidth() - 25.0f);

            for (int col = 0; col < 8; ++col)
            {
                g.setColour(
                    (row + col) % 2 == 0
                    ? juce::Colour(0xff315c4b)
                    : juce::Colour(0xff293d37));

                g.fillRoundedRectangle(
                    (float)(gridX + col * blockWidth + 2),
                    (float)(y + 2),
                    (float)(blockWidth - 5),
                    14.0f, 3.0f);
            }
        }

        // Mixer
        const int mixerY = 685;

        g.setColour(juce::Colour(0xff202733));
        g.fillRoundedRectangle(
            25.0f, (float)mixerY,
            (float)getWidth() - 50.0f,
            120.0f, 8.0f);

        g.setColour(green);
        g.setFont(juce::Font(17.0f, juce::Font::bold));
        g.drawText("MIXER",
                   40, mixerY + 7,
                   200, 25, juce::Justification::left);

        const juce::String channels[] = {
            "MASTER", "KICK", "CLAP", "HI-HAT", "SNARE"
        };

        const int channelWidth = 105;

        for (int i = 0; i < 5; ++i)
        {
            const int x = 45 + i * channelWidth;

            g.setColour(panel);
            g.fillRoundedRectangle(
                (float)x, (float)(mixerY + 38),
                85.0f, 70.0f, 5.0f);

            g.setColour(green);
            g.fillRoundedRectangle(
                (float)(x + 37), (float)(mixerY + 48),
                10.0f, 43.0f, 3.0f);

            g.setColour(juce::Colours::white);
            g.setFont(11.0f);
            g.drawText(channels[i],
                       x, mixerY + 91,
                       85, 15, juce::Justification::centred);
        }
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced(30);

        title.setBounds(area.removeFromTop(38));
        info.setBounds(area.removeFromTop(22));

        area.removeFromTop(8);

        auto transport = area.removeFromTop(40);

        playButton.setBounds(transport.removeFromLeft(85));
        transport.removeFromLeft(8);
        stopButton.setBounds(transport.removeFromLeft(85));
        transport.removeFromLeft(25);
        bpmLabel.setBounds(transport.removeFromLeft(40));
        bpmSlider.setBounds(transport.removeFromLeft(150));
        transport.removeFromLeft(20);
        loadButton.setBounds(transport.removeFromLeft(130));

        area.removeFromTop(8);
        status.setBounds(area.removeFromTop(22));

        area.removeFromTop(12);
        rackTitle.setBounds(area.removeFromTop(30));

        area.removeFromTop(8);

        const int labelWidth = 90;
        const int gap = 5;
        const int stepWidth =
            (area.getWidth() - labelWidth - 15 * gap) / 16;

        for (int row = 0; row < 4; ++row)
        {
            auto line = area.removeFromTop(42);

            channelLabels[row].setBounds(
                line.removeFromLeft(labelWidth));

            for (int col = 0; col < 16; ++col)
            {
                stepButtons[row][col]->setBounds(
                    line.removeFromLeft(stepWidth));

                line.removeFromLeft(gap);
            }

            area.removeFromTop(4);
        }

        area.removeFromTop(12);
        volume.setBounds(area.removeFromTop(28));

        area.removeFromTop(12);
        keyboard.setBounds(area.removeFromTop(80));
    }

private:
    juce::Label title, info, status, rackTitle, bpmLabel;
    juce::Label channelLabels[4];

    juce::TextButton playButton, stopButton, loadButton;
    juce::Slider bpmSlider, volume;

    juce::MidiKeyboardState midiState;
    juce::MidiKeyboardComponent keyboard;

    juce::AudioPluginFormatManager formats;
    std::unique_ptr<juce::AudioPluginInstance> plugin;
    std::unique_ptr<PluginWindow> pluginWindow;
    juce::CriticalSection pluginLock;

    juce::LookAndFeel_V4 lookAndFeel;

    std::array<std::array<std::atomic<bool>, 16>, 4> steps;
    std::unique_ptr<juce::TextButton> stepButtons[4][16];

    const int drumNotes[4] { 36, 39, 42, 38 };

    std::array<int64_t, 4> pendingNoteOff {
        -1, -1, -1, -1
    };

    std::atomic<bool> playing { false };
    std::atomic<bool> resetSequence { true };
    std::atomic<double> bpm { 140.0 };
    std::atomic<float> gain { 0.8f };
    std::atomic<int64_t> audioClock { 0 };

    double sampleRate = 44100.0;
    int blockSize = 512;

    int currentStep = 0;
    int64_t nextStepSample = 0;

    void setStep(int row, int col, bool enabled)
    {
        steps[row][col].store(enabled);

        if (stepButtons[row][col])
            stepButtons[row][col]->setToggleState(
                enabled, juce::dontSendNotification);
    }


    void loadPlugin()
    {
        auto chooser = std::make_shared<juce::FileChooser>(
            "VST3 Plugin-Ordner auswählen",
            juce::File::getSpecialLocation(
                juce::File::userHomeDirectory));

        chooser->launchAsync(
            juce::FileBrowserComponent::canSelectDirectories,
            [this, chooser](const juce::FileChooser& fc)
            {
                auto file = fc.getResult();

                if (!file.isDirectory())
                {
                    status.setText(
                        "Kein Plugin-Ordner ausgewählt",
                        juce::dontSendNotification);
                    return;
                }

                juce::OwnedArray<juce::PluginDescription> descriptions;

                for (int i = 0; i < formats.getNumFormats(); ++i)
                {
                    auto* format = formats.getFormat(i);

                    if (format->getName().containsIgnoreCase("VST3"))
                        format->findAllTypesForFile(
                            descriptions, file.getFullPathName());
                }

                if (descriptions.isEmpty())
                {
                    status.setText(
                        "Kein VST3 Plugin gefunden",
                        juce::dontSendNotification);
                    return;
                }

                juce::String error;

                auto instance = formats.createPluginInstance(
                    *descriptions[0], sampleRate, blockSize, error);

                if (!instance)
                {
                    status.setText(
                        "Plugin-Fehler: " + error,
                        juce::dontSendNotification);
                    return;
                }

                {
                    const juce::ScopedLock lock(pluginLock);

                    pluginWindow.reset();

                    if (plugin)
                        plugin->releaseResources();

                    plugin = std::move(instance);
                    plugin->prepareToPlay(sampleRate, blockSize);

                    if (plugin->hasEditor())
                    {
                        auto* editor = plugin->createEditor();

                        if (editor != nullptr)
                            pluginWindow =
                                std::make_unique<PluginWindow>(editor);
                    }
                }

                status.setText(
                    "VST3 geladen: " + descriptions[0]->name,
                    juce::dontSendNotification);
            });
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
        centreWithSize(1250, 850);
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
        return "0.2.0";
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
