
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include <array>
#include <algorithm>
#include <atomic>
#include <memory>
#include <cmath>
#include <cstdint>
#include <functional>
#include <utility>
#include <vector>

class PianoRollComponent : public juce::Component
{
public:
    PianoRollComponent()
    {
        setWantsKeyboardFocus(true);
        for (auto& note : notes)
            for (auto& step : note)
                step.store(false);
        for (auto& note : velocities)
            for (auto& step : note)
                step.store(0.8f);
        for (auto& note : noteLengths)
            for (auto& step : note)
                step.store(1.0f);
//         setTooltip("Klicke in das Raster, um MIDI-Noten zu setzen oder zu entfernen. Ctrl+Z macht Piano-Roll-Bearbeitungen rückgängig, Ctrl+Y stellt sie wieder her. Mausrad ändert die Velocity. Ctrl+Shift+Alt+Entf leert das gesamte Raster. Ctrl+Shift+Alt+Pos1 transponiert aktive Noten einen Halbton nach oben; Ctrl+Shift+Alt+Ende einen Halbton nach unten. Ctrl+Shift+Alt+Bild auf transponiert eine Oktave nach oben; Ctrl+Shift+Alt+Bild ab eine Oktave nach unten; Ctrl+Shift+Alt+, verschiebt alle Noten einen Step nach links, Ctrl+Shift+Alt+. einen Step nach rechts (zyklisch); Ctrl+Shift+Alt+W kehrt die Step-Reihenfolge um; Ctrl+Shift+Alt+Rücktaste spiegelt die Velocity aktiver Noten; Ctrl+Shift+Alt+J erzeugt ein leiseres Echo vier Steps später; Ctrl+Shift+Alt+7 betont Viertelnoten im Piano Roll; Ctrl+Shift+Alt+8 humanisiert die Velocity aktiver Noten leicht; Ctrl+Shift+Alt+9 erzeugt einen Velocity-Crescendo-Verlauf; Ctrl+Shift+Alt+6 normalisiert die maximale Velocity auf 90 % und erhält die Dynamikverhältnisse; Ctrl+Shift+Alt+F1 spiegelt die Melodie vertikal innerhalb ihres Tonumfangs; Ctrl+Shift+Alt+F2 erzeugt ein Decrescendo von 100 % auf 35 %; Ctrl+Shift+Alt+F13 betont die Offbeats im Piano Roll; Ctrl+Shift+Alt+: erzeugt eine rhythmische Velocity-Welle über 16 Steps; Ctrl+Shift+Alt+2 ergänzt Oktav-Doubles ohne Originalnoten zu verändern; Ctrl+Shift+Alt+5 erzeugt einen alternierenden Achtelnoten-Akzent im Piano Roll. Ctrl+Shift+Alt+4 glättet Velocity-Sprünge benachbarter aktiver Noten; Ctrl+Shift+Alt+F3 kehrt die Velocity-Dynamik aktiver Noten um; Ctrl+Shift+Alt+F24 quantisiert sie auf vier Dynamikstufen; Ctrl+Shift+Alt+µ quantisiert sie auf acht feinere Dynamikstufen; Ctrl+Shift+Alt+F4 rotiert Velocity-Werte zyklisch je Tonhöhe; Ctrl+Shift+Alt+= verstärkt den Velocity-Kontrast um 25 % um den Mittelwert. Ctrl+Shift+Alt+L verteilt aktive Velocity-Werte gleichmäßig auf den Bereich 25 % bis 85 %. Ctrl+Shift+Alt+F5 komprimiert Velocity-Spitzen oberhalb 65 % im Verhältnis 2:1. Ctrl+Shift+Alt+/ hebt Velocity-Werte aktiver Noten auf mindestens 30 % an. Ctrl+Shift+Alt+3 erzeugt einen schrittweisen Velocity-Decay je Tonhöhe. Ctrl+Shift+Alt+? akzentuiert jede dritte aktive Note je Tonhöhe. Ctrl+Shift+Alt+# erzeugt einen abwechselnden kräftigen und sanften Anschlag je Tonhöhe. Ctrl+Shift+Alt+) formt einen symmetrischen Velocity-Swell über die aktiven Noten jeder Tonhöhe. Ctrl+Shift+Alt+| gleicht die Velocity je Tonhöhe zum eigenen Mittelwert aus. Ctrl+Shift+Alt+F15 betont Viertelnoten im Four-on-the-floor-Muster; Ctrl+Shift+Alt+§ erzeugt einen 3-2-Clave-Groove mit fünf Akzenten pro Takt; Ctrl+Shift+Alt+¶ betont die späten 16tel-Offbeats vor jedem Beat; Ctrl+Shift+Alt+¤ akzentuiert den Backbeat auf Steps 5 und 13. Ctrl+Shift+Alt+M schaltet das Metronom; Ctrl+Shift+Alt+0 setzt das Tempo auf 140 BPM; Ctrl+Shift+Alt+@ erzeugt einen gleichmäßigen Dreier-Puls auf jedem dritten Step; Ctrl+Shift+Alt+{ betont die Achtel-Offbeats auf Steps 3, 7, 11 und 15; Ctrl+Shift+Alt+¦ formt einen gemeinsamen Velocity-Swell über den ganzen Takt; Ctrl+Shift+Alt+° formt einen vierstufigen Velocity-Puls innerhalb jedes Beats; Ctrl+Shift+Alt+¬ gleicht die Velocity sanft über den Tonhöhenbereich aus; Ctrl+Shift+Alt+¡ macht Achtel-Offbeats zu leisen Ghost-Notes; Ctrl+Shift+Alt+¢ begrenzt die Velocity aktiver Noten auf maximal 85 %. Ctrl+Shift+Alt+£ normalisiert die durchschnittliche Velocity aktiver Noten auf 70 % und erhält möglichst die Dynamikverhältnisse. Ctrl+Shift+Alt+¥ komprimiert die Velocity-Dynamik aktiver Noten um 50 % um ihren Mittelwert. Ctrl+Shift+Alt+¨ verstärkt den Velocity-Kontrast aktiver Noten um 50 % um ihren Mittelwert. Ctrl+Shift+Alt+± begrenzt aktive Velocity-Werte auf den Bereich 20 % bis 90 %. Ctrl+Shift+Alt+~ wendet eine sanfte Velocity-Kurve an und hebt mittlere Anschläge an, ohne Maximalwerte zu verändern. Ctrl+Shift+Alt+† quantisiert die Velocity aktiver Noten auf 16 feine Dynamikstufen. Ctrl+Shift+Alt+‡ quantisiert die Velocity aktiver Noten auf 12 Dynamikstufen für einen ausgewogenen Mittelweg zwischen grober und feiner Abstufung. Ctrl+Shift+Alt+‰ quantisiert die Velocity aktiver Noten auf 24 besonders feine Dynamikstufen. Ctrl+Shift+Alt+© betont den ersten Einsatz jeder Tonhöhe um 15 % und senkt den letzten Einsatz um 10 %. Ctrl+Shift+Alt+® betont die mittlere Note jeder Tonhöhenphrase (bei gerader Notenzahl beide mittleren Noten) um 12 %. Ctrl+Shift+Alt+™ senkt die inneren Noten jeder Tonhöhenphrase um 8 %, während erster und letzter Einsatz erhalten bleiben. Ctrl+Shift+Alt+⁂ akzentuiert Wiedereinsätze nach mindestens einem freien Step je Tonhöhe um 10 %. Ctrl+Shift+Alt+« formt die letzten drei Einsätze jeder Tonhöhe als Decrescendo mit 6 %, 12 % und 18 % weniger Velocity. Ctrl+Shift+Alt+· senkt die letzte Note vor jeder Pause je Tonhöhe um 10 % ab. Ctrl+Shift+Alt+¿ betont isolierte Einzelnoten ohne direkt benachbarte Note je Tonhöhe um 8 %. Ctrl+Shift+Alt+⁎ betont Wiedereinsätze nach mindestens zwei freien Steps je Tonhöhe um 15 %. Ctrl+Shift+Alt+✦ betont die zweite Note jedes direkt benachbarten Notenpaars je Tonhöhe um 8 %. Ctrl+Shift+Alt+◆ akzentuiert Wiedereinsätze proportional zur Pausenlänge: +4 % je freiem Step, maximal +20 %. Ctrl+Shift+Alt+※ reduziert Velocity in gleichzeitig gespielten Akkorden um 4 % je zusätzlicher Note, maximal 25 % pro Step. Ctrl+Shift+Alt+∴ senkt aufeinanderfolgende Wiederholungen derselben Tonhöhe stufenweise um 5 % je Fortsetzung, maximal 20 %. Ctrl+Shift+Alt+∵ hebt bei Akkorden Grundton und höchste Stimme um 10 % hervor und senkt Innenstimmen um 5 %. Ctrl+Shift+Alt+∷ komprimiert Velocity-Unterschiede innerhalb jedes Akkords um 30 % und erhält den mittleren Anschlag. Ctrl+Shift+Alt+⁜ hebt aktive Noten unter 55 % um 25 % des Abstands zur 55-%-Schwelle an; lautere Noten bleiben unverändert. Ctrl+Shift+Alt+∺ erweitert Velocity-Abstände innerhalb jedes Akkords um 20 % um den Akkordmittelwert; Ctrl+Shift+Alt+∻ betont nur die tiefste Stimme jedes Mehrklangs um 12 % als Bassanker. Ctrl+Shift+Alt+∼ staffelt die Velocity in Akkorden aufsteigend: +3 % je höhere Stimme, maximal +15 %; Ctrl+Shift+Alt+≋ betont die mittlere Akkordstimme bzw. bei gerader Stimmenzahl beide mittleren Stimmen um 8 %. Ctrl+Shift+Alt+∽ betont ausschließlich die höchste Stimme jedes Mehrklangs um 10 %; Einzelnoten bleiben unverändert. ");
    }

    bool isNoteActive(int pitchRow, int step) const
    {
        return pitchRow >= 0 && pitchRow < 24 && step >= 0 && step < 16
            && notes[(size_t)pitchRow][(size_t)step].load();
    }

    float getNoteVelocity(int pitchRow, int step) const
    {
        if (pitchRow < 0 || pitchRow >= 24 || step < 0 || step >= 16)
            return 0.8f;
        return velocities[(size_t)pitchRow][(size_t)step].load();
    }

    float getNoteLength(int pitchRow, int step) const
    {
        if (pitchRow < 0 || pitchRow >= 24 || step < 0 || step >= 16)
            return 1.0f;
        return noteLengths[(size_t)pitchRow][(size_t)step].load();
    }

    void setNoteData(int pitchRow, int step, bool active, float velocity, float length)
    {
        if (pitchRow < 0 || pitchRow >= 24 || step < 0 || step >= 16)
            return;
        notes[(size_t)pitchRow][(size_t)step].store(active);
        velocities[(size_t)pitchRow][(size_t)step].store(juce::jlimit(0.01f, 1.0f, velocity));
        noteLengths[(size_t)pitchRow][(size_t)step].store(juce::jlimit(0.25f, (float)(16 - step), length));
        repaint();
    }

    void clearAllNotes()
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        for (auto& note : notes)
            for (auto& step : note)
                step.store(false);
        for (auto& note : velocities)
            for (auto& step : note)
                step.store(0.8f);
        for (auto& note : noteLengths)
            for (auto& step : note)
                step.store(1.0f);
        repaint();
    }

    void scaleNoteVelocities(float multiplier)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(multiplier) || multiplier <= 0.0f)
            return;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * multiplier));
                }
        repaint();
    }

    void invertNoteVelocities()
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        // Spiegelt die Dynamik aktiver Noten: leise wird laut und laut wird leise.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = juce::jlimit(0.01f, 1.0f,
                        velocities[(size_t)row][(size_t)step].load());
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, 1.01f - current));
                }
        repaint();
    }

    void transposeNotes(int semitones)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (semitones == 0)
            return;

        // Snapshot first so overlapping source/destination rows cannot overwrite notes.
        std::array<std::array<bool, 16>, 24> noteSnapshot {};
        std::array<std::array<float, 16>, 24> velocitySnapshot {};
        std::array<std::array<float, 16>, 24> lengthSnapshot {};
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
            {
                noteSnapshot[(size_t)row][(size_t)step] = notes[(size_t)row][(size_t)step].load();
                velocitySnapshot[(size_t)row][(size_t)step] = velocities[(size_t)row][(size_t)step].load();
                lengthSnapshot[(size_t)row][(size_t)step] = noteLengths[(size_t)row][(size_t)step].load();
                notes[(size_t)row][(size_t)step].store(false);
                velocities[(size_t)row][(size_t)step].store(0.8f);
                noteLengths[(size_t)row][(size_t)step].store(1.0f);
            }

        for (int row = 0; row < 24; ++row)
        {
            const int destinationRow = row - semitones;
            if (destinationRow < 0 || destinationRow >= 24)
                continue;
            for (int step = 0; step < 16; ++step)
                if (noteSnapshot[(size_t)row][(size_t)step])
                {
                    notes[(size_t)destinationRow][(size_t)step].store(true);
                    velocities[(size_t)destinationRow][(size_t)step].store(
                        velocitySnapshot[(size_t)row][(size_t)step]);
                    noteLengths[(size_t)destinationRow][(size_t)step].store(
                        juce::jmin(lengthSnapshot[(size_t)row][(size_t)step], (float)(16 - step)));
                }
        }
        repaint();
    }

    void shiftNotesBySteps(int amount)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (amount == 0)
            return;
        std::array<std::array<bool, 16>, 24> noteSnapshot {};
        std::array<std::array<float, 16>, 24> velocitySnapshot {};
        std::array<std::array<float, 16>, 24> lengthSnapshot {};
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
            {
                noteSnapshot[(size_t)row][(size_t)step] = notes[(size_t)row][(size_t)step].load();
                velocitySnapshot[(size_t)row][(size_t)step] = velocities[(size_t)row][(size_t)step].load();
                lengthSnapshot[(size_t)row][(size_t)step] = noteLengths[(size_t)row][(size_t)step].load();
            }
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
            {
                const int sourceStep = (step - amount + 16 * 16) % 16;
                notes[(size_t)row][(size_t)step].store(noteSnapshot[(size_t)row][(size_t)sourceStep]);
                velocities[(size_t)row][(size_t)step].store(
                    velocitySnapshot[(size_t)row][(size_t)sourceStep]);
                noteLengths[(size_t)row][(size_t)step].store(noteSnapshot[(size_t)row][(size_t)sourceStep]
                    ? juce::jmin(lengthSnapshot[(size_t)row][(size_t)sourceStep], (float)(16 - step)) : 1.0f);
            }
        repaint();
    }

    void echoNotesBySteps(int stepOffset, float velocityScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (stepOffset == 0 || !std::isfinite(velocityScale) || velocityScale <= 0.0f)
            return;

        std::array<std::array<bool, 16>, 24> noteSnapshot {};
        std::array<std::array<float, 16>, 24> velocitySnapshot {};
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
            {
                noteSnapshot[(size_t)row][(size_t)step] = notes[(size_t)row][(size_t)step].load();
                velocitySnapshot[(size_t)row][(size_t)step] = velocities[(size_t)row][(size_t)step].load();
            }

        // Add a quieter repeat without moving or replacing any original notes.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (noteSnapshot[(size_t)row][(size_t)step])
                {
                    const int destination = (step + stepOffset % 16 + 16) % 16;
                    if (!noteSnapshot[(size_t)row][(size_t)destination])
                    {
                        notes[(size_t)row][(size_t)destination].store(true);
                        velocities[(size_t)row][(size_t)destination].store(
                            juce::jlimit(0.01f, 1.0f,
                                velocitySnapshot[(size_t)row][(size_t)step] * velocityScale));
                    }
                }
        repaint();
    }

    void humanizeNoteVelocities(float amount)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(amount) || amount <= 0.0f)
            return;

        juce::Random random;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    const float variation = (random.nextFloat() * 2.0f - 1.0f) * amount;
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current + variation));
                }
        repaint();
    }

    void normalizeNoteVelocities(float targetPeak)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(targetPeak) || targetPeak <= 0.0f)
            return;

        targetPeak = juce::jlimit(0.01f, 1.0f, targetPeak);
        float peak = 0.0f;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                    peak = juce::jmax(peak,
                        velocities[(size_t)row][(size_t)step].load());

        if (peak <= 0.0f)
            return;

        const float scale = targetPeak / peak;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f,
                            velocities[(size_t)row][(size_t)step].load() * scale));
        repaint();
    }

    void applyBeatPulseVelocity()
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        // Vierstufige Dynamikform je Beat: Grundschlag, Anhebung, Nachdruck, Entspannung.
        constexpr float beatShape[4] = { 0.88f, 1.00f, 0.94f, 0.82f };
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * beatShape[step % 4]));
                }
        repaint();
    }

    void applyPitchRegisterVelocityBalance(float lowRowScale, float highRowScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(lowRowScale) || !std::isfinite(highRowScale)
            || lowRowScale <= 0.0f || highRowScale <= 0.0f)
            return;

        // Verteilt die Anschlagsstärke sanft über den Tonhöhenbereich.
        for (int row = 0; row < 24; ++row)
        {
            const float position = (float)row / 23.0f;
            const float scale = lowRowScale + (highRowScale - lowRowScale) * position;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * scale));
                }
        }
        repaint();
    }

    void applyOffbeatGhostNotes(float ghostScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(ghostScale) || ghostScale <= 0.0f)
            return;

        // Leise Ghost-Notes auf den Achtel-Offbeats (Steps 3, 7, 11 und 15).
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load()
                    && (step % 4) == 2)
                {
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * ghostScale));
                }
        repaint();
    }

    void applyGlobalVelocitySwell()
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        // Ein gemeinsamer Dynamikbogen: leise am Taktanfang/-ende, laut in der Mitte.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float position = (float)step / 15.0f;
                    const float envelope = 0.35f + 0.65f
                        * (1.0f - std::abs(2.0f * position - 1.0f));
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, envelope));
                }
        repaint();
    }

    void applyVelocityRamp(float startVelocity, float endVelocity)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(startVelocity) || !std::isfinite(endVelocity))
            return;

        startVelocity = juce::jlimit(0.01f, 1.0f, startVelocity);
        endVelocity = juce::jlimit(0.01f, 1.0f, endVelocity);

        // Erzeugt einen gleichmäßigen Crescendo-/Decrescendo-Verlauf über 16 Steps.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float position = (float)step / 15.0f;
                    const float velocity = startVelocity
                        + (endVelocity - startVelocity) * position;
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, velocity));
                }
        repaint();
    }

    void applyQuarterNoteAccents(float accentBoost, float otherScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || !std::isfinite(otherScale)
            || accentBoost < 0.0f || otherScale <= 0.0f)
            return;

        // Betont die vier Viertelnoten-Positionen eines 16-Step-Takts.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float factor = (step % 4 == 0) ? accentBoost : otherScale;
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * factor));
                }
        repaint();
    }

    void applyOffbeatAccents(float accentBoost, float otherScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || !std::isfinite(otherScale)
            || accentBoost <= 0.0f || otherScale <= 0.0f)
            return;

        // Hebt die Offbeats (Steps 3, 7, 11 und 15) hervor.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const bool isOffbeat = (step % 4 == 2);
                    const float factor = isOffbeat ? accentBoost : otherScale;
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * factor));
                }
        repaint();
    }

    void applyAlternatingStepAccents(float accentBoost, float otherScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || !std::isfinite(otherScale)
            || accentBoost <= 0.0f || otherScale <= 0.0f)
            return;

        // Betont jeden zweiten Step und erzeugt so einen gleichmäßigen Achtelnoten-Puls.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float factor = (step % 2 == 0) ? accentBoost : otherScale;
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * factor));
                }
        repaint();
    }

    void smoothNoteVelocities()
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        // Glättet Velocity-Sprünge innerhalb jeder Tonhöhe, ohne Noten zu verschieben.
        std::array<std::array<float, 16>, 24> snapshot {};
        std::array<std::array<bool, 16>, 24> active {};
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
            {
                active[(size_t)row][(size_t)step] = notes[(size_t)row][(size_t)step].load();
                snapshot[(size_t)row][(size_t)step] =
                    velocities[(size_t)row][(size_t)step].load();
            }

        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (active[(size_t)row][(size_t)step])
                {
                    float total = 2.0f * snapshot[(size_t)row][(size_t)step];
                    float weight = 2.0f;
                    if (step > 0 && active[(size_t)row][(size_t)(step - 1)])
                    {
                        total += snapshot[(size_t)row][(size_t)(step - 1)];
                        weight += 1.0f;
                    }
                    if (step < 15 && active[(size_t)row][(size_t)(step + 1)])
                    {
                        total += snapshot[(size_t)row][(size_t)(step + 1)];
                        weight += 1.0f;
                    }
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, total / weight));
                }
        repaint();
    }

    void quantizeNoteVelocities(int levels)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (levels < 2)
            return;

        const float intervals = (float)(levels - 1);
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = juce::jlimit(0.01f, 1.0f,
                        velocities[(size_t)row][(size_t)step].load());
                    const float quantized = juce::roundToInt(current * intervals) / intervals;
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, quantized));
                }
        repaint();
    }

    void rotateNoteVelocitiesByStep()
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        // Verschiebt Velocity-Werte zyklisch zwischen aktiven Steps derselben Tonhöhe.
        // Noten, Positionen und Tonhöhen bleiben dabei unverändert.
        for (int row = 0; row < 24; ++row)
        {
            std::array<int, 16> activeSteps {};
            std::array<float, 16> velocitySnapshot {};
            int count = 0;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    activeSteps[(size_t)count] = step;
                    velocitySnapshot[(size_t)count] =
                        velocities[(size_t)row][(size_t)step].load();
                    ++count;
                }

            if (count > 1)
                for (int i = 0; i < count; ++i)
                {
                    const int source = (i + count - 1) % count;
                    velocities[(size_t)row][(size_t)activeSteps[(size_t)i]].store(
                        velocitySnapshot[(size_t)source]);
                }
        }
        repaint();
    }

    void expandNoteVelocityContrast(float amount)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(amount) || amount < 0.0f)
            return;

        // Vergrößert Abstände zum Mittelwert; der mittlere Dynamikwert bleibt erhalten.
        float total = 0.0f;
        int count = 0;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    total += juce::jlimit(0.01f, 1.0f,
                        velocities[(size_t)row][(size_t)step].load());
                    ++count;
                }

        if (count == 0)
            return;

        const float average = total / (float)count;
        const float contrast = juce::jlimit(0.0f, 2.0f, amount);
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = juce::jlimit(0.01f, 1.0f,
                        velocities[(size_t)row][(size_t)step].load());
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f,
                            average + (current - average) * (1.0f + contrast)));
                }
        repaint();
    }

    void fitNoteVelocitiesToRange(float targetMinimum, float targetMaximum)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(targetMinimum) || !std::isfinite(targetMaximum))
            return;

        targetMinimum = juce::jlimit(0.01f, 1.0f, targetMinimum);
        targetMaximum = juce::jlimit(targetMinimum, 1.0f, targetMaximum);

        float sourceMinimum = 1.0f;
        float sourceMaximum = 0.01f;
        int count = 0;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float value = juce::jlimit(0.01f, 1.0f,
                        velocities[(size_t)row][(size_t)step].load());
                    sourceMinimum = juce::jmin(sourceMinimum, value);
                    sourceMaximum = juce::jmax(sourceMaximum, value);
                    ++count;
                }

        if (count == 0)
            return;

        const float sourceSpan = sourceMaximum - sourceMinimum;
        const float targetSpan = targetMaximum - targetMinimum;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = juce::jlimit(0.01f, 1.0f,
                        velocities[(size_t)row][(size_t)step].load());
                    const float normalized = sourceSpan > 0.0001f
                        ? (current - sourceMinimum) / sourceSpan : 0.5f;
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, targetMinimum + normalized * targetSpan));
                }
        repaint();
    }

    void compressNoteVelocityPeaks(float threshold, float ratio)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(threshold) || !std::isfinite(ratio) || ratio < 1.0f)
            return;

        threshold = juce::jlimit(0.01f, 0.99f, threshold);
        ratio = juce::jlimit(1.0f, 10.0f, ratio);

        // Komprimiert nur Velocity-Anteile oberhalb der Schwelle; leisere Noten bleiben unverändert.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = juce::jlimit(0.01f, 1.0f,
                        velocities[(size_t)row][(size_t)step].load());
                    const float compressed = current > threshold
                        ? threshold + (current - threshold) / ratio : current;
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, compressed));
                }
        repaint();
    }

    void applyAlternatingVelocityPulse(float strongScale, float softScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(strongScale) || !std::isfinite(softScale)
            || strongScale <= 0.0f || softScale <= 0.0f)
            return;

        // Wechselt je Tonhöhe zwischen kräftigem und zurückgenommenem Anschlag.
        for (int row = 0; row < 24; ++row)
        {
            int activeOrdinal = 0;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float factor = (activeOrdinal % 2 == 0)
                        ? strongScale : softScale;
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * factor));
                    ++activeOrdinal;
                }
        }
        repaint();
    }

    void applyEveryThirdNoteAccents(float accentBoost, float otherScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || !std::isfinite(otherScale)
            || accentBoost <= 0.0f || otherScale <= 0.0f)
            return;

        // Setzt je Tonhöhe einen Akzent auf jede dritte aktive Note.
        for (int row = 0; row < 24; ++row)
        {
            int activeOrdinal = 0;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float factor = (activeOrdinal % 3 == 2)
                        ? accentBoost : otherScale;
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * factor));
                    ++activeOrdinal;
                }
        }
        repaint();
    }

    void applyProgressiveVelocityDecay(float decayFactor)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(decayFactor) || decayFactor <= 0.0f)
            return;

        const float safeDecay = juce::jlimit(0.5f, 1.0f, decayFactor);
        // Jede Tonhöhe erhält ihren eigenen Verlauf: aufeinanderfolgende aktive Noten
        // werden in Step-Reihenfolge schrittweise leiser.
        for (int row = 0; row < 24; ++row)
        {
            int activeOrdinal = 0;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    const float scale = std::pow(safeDecay, (float)activeOrdinal);
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * scale));
                    ++activeOrdinal;
                }
        }
        repaint();
    }

    void applyVelocitySwell(float edgeScale, float peakScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(edgeScale) || !std::isfinite(peakScale)
            || edgeScale <= 0.0f || peakScale <= 0.0f)
            return;

        edgeScale = juce::jlimit(0.1f, 1.0f, edgeScale);
        peakScale = juce::jlimit(1.0f, 2.0f, peakScale);

        // Formt je Tonhöhe einen symmetrischen Velocity-Bogen über alle aktiven Noten.
        for (int row = 0; row < 24; ++row)
        {
            int activeCount = 0;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                    ++activeCount;

            int activeOrdinal = 0;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float position = activeCount > 1
                        ? (float)activeOrdinal / (float)(activeCount - 1) : 0.5f;
                    const float envelope = 0.5f - 0.5f * std::cos(juce::MathConstants<float>::twoPi * position);
                    const float scale = edgeScale + (peakScale - edgeScale) * envelope;
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * scale));
                    ++activeOrdinal;
                }
        }
        repaint();
    }

    void applyStepVelocityWave(float depth)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(depth))
            return;

        depth = juce::jlimit(0.0f, 0.4f, depth);
        // Gemeinsamer rhythmischer Dynamikpuls anhand der absoluten Step-Position.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float phase = juce::MathConstants<float>::twoPi
                        * (float)step / 16.0f;
                    const float scale = 1.0f + depth * std::cos(phase);
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * scale));
                }
        repaint();
    }

    void applyThreeThreeTwoVelocityGroove(float accentBoost, float otherScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || !std::isfinite(otherScale)
            || accentBoost <= 0.0f || otherScale <= 0.0f)
            return;

        // 3-3-2-Akzentmuster über 16 Steps: 0, 3, 6, 8, 11 und 14.
        constexpr std::array<bool, 16> accentedSteps {
            true, false, false, true, false, false, true, false,
            true, false, false, true, false, false, true, false
        };
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float factor = accentedSteps[(size_t)step]
                        ? accentBoost : otherScale;
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * factor));
                }
        repaint();
    }

    void applyFourOnFloorVelocityGroove(float accentBoost, float otherScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || !std::isfinite(otherScale)
            || accentBoost <= 0.0f || otherScale <= 0.0f)
            return;

        // Viertelnoten-Akzente auf Steps 1, 5, 9 und 13 (0-basiert: 0, 4, 8, 12).
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const bool quarterNote = (step % 4) == 0;
                    const float factor = quarterNote ? accentBoost : otherScale;
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * factor));
                }
        repaint();
    }


    void applyThreeTwoClaveVelocityGroove(float accentBoost, float otherScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || !std::isfinite(otherScale)
            || accentBoost <= 0.0f || otherScale <= 0.0f)
            return;

        // 3-2-Clave auf 16 Steps: Akzente auf den Steps 1, 4, 7, 9 und 12.
        constexpr std::array<bool, 16> accentedSteps {
            true, false, false, true, false, false, true, false,
            true, false, false, true, false, false, false, false
        };
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float factor = accentedSteps[(size_t)step]
                        ? accentBoost : otherScale;
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * factor));
                }
        repaint();
    }

    void applyLateSixteenthAccents(float accentBoost, float otherScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || !std::isfinite(otherScale)
            || accentBoost <= 0.0f || otherScale <= 0.0f)
            return;

        // Akzentuiert jeweils den letzten 16tel-Step vor dem nächsten Beat.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const bool lateSixteenth = (step % 4) == 3;
                    const float factor = lateSixteenth ? accentBoost : otherScale;
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * factor));
                }
        repaint();
    }

    void applyBackbeatAccents(float accentBoost, float otherScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || !std::isfinite(otherScale)
            || accentBoost <= 0.0f || otherScale <= 0.0f)
            return;

        // Backbeat im 4/4-Takt: Beats 2 und 4 liegen auf den Steps 5 und 13.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const bool isBackbeat = (step == 4 || step == 12);
                    const float factor = isBackbeat ? accentBoost : otherScale;
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * factor));
                }
        repaint();
    }



    void applyEighthNoteOffbeatAccents(float accentBoost, float otherScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || !std::isfinite(otherScale)
            || accentBoost <= 0.0f || otherScale <= 0.0f)
            return;

        // Achtel-Offbeats liegen im 16-Step-Raster auf den Steps 3, 7, 11 und 15.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const bool eighthNoteOffbeat = (step % 4) == 2;
                    const float factor = eighthNoteOffbeat ? accentBoost : otherScale;
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * factor));
                }
        repaint();
    }

    void applyTripletFeelAccents(float accentBoost, float otherScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || !std::isfinite(otherScale)
            || accentBoost <= 0.0f || otherScale <= 0.0f)
            return;

        // Gleichmäßige Dreiergruppen: jeder dritte 16tel-Step erhält den Pulsakzent.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const bool tripletPulse = (step % 3) == 0;
                    const float factor = tripletPulse ? accentBoost : otherScale;
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * factor));
                }
        repaint();
    }

    void applyVelocityCentering(float strength)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(strength))
            return;

        strength = juce::jlimit(0.0f, 1.0f, strength);
        // Zieht die Velocity-Werte jeder Tonhöhe kontrolliert zum eigenen Mittelwert.
        // Der mittlere Anschlag bleibt erhalten, extreme Unterschiede werden reduziert.
        for (int row = 0; row < 24; ++row)
        {
            float total = 0.0f;
            int activeCount = 0;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    total += velocities[(size_t)row][(size_t)step].load();
                    ++activeCount;
                }

            if (activeCount < 2)
                continue;

            const float mean = total / (float)activeCount;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    const float centered = current + (mean - current) * strength;
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, centered));
                }
        }
        repaint();
    }

    void applyNoteVelocityFloor(float minimumVelocity)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(minimumVelocity))
            return;

        minimumVelocity = juce::jlimit(0.01f, 1.0f, minimumVelocity);
        bool changed = false;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = juce::jlimit(0.01f, 1.0f,
                        velocities[(size_t)row][(size_t)step].load());
                    if (current < minimumVelocity)
                    {
                        velocities[(size_t)row][(size_t)step].store(minimumVelocity);
                        changed = true;
                    }
                }
        if (changed)
            repaint();
    }

    void applyNoteVelocityCeiling(float maximumVelocity)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(maximumVelocity))
            return;

        maximumVelocity = juce::jlimit(0.01f, 1.0f, maximumVelocity);
        bool changed = false;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    if (current > maximumVelocity)
                    {
                        velocities[(size_t)row][(size_t)step].store(maximumVelocity);
                        changed = true;
                    }
                }
        if (changed)
            repaint();
    }

    void applyPitchPhraseArticulation(float firstAccent, float lastScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(firstAccent) || !std::isfinite(lastScale)
            || firstAccent <= 0.0f || lastScale <= 0.0f)
            return;

        // Betont den ersten Einsatz jeder Tonhöhe und nimmt dem letzten Einsatz etwas Energie.
        for (int row = 0; row < 24; ++row)
        {
            int firstStep = -1;
            int lastStep = -1;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    if (firstStep < 0)
                        firstStep = step;
                    lastStep = step;
                }

            if (firstStep < 0)
                continue;

            const float firstVelocity = velocities[(size_t)row][(size_t)firstStep].load();
            velocities[(size_t)row][(size_t)firstStep].store(
                juce::jlimit(0.01f, 1.0f, firstVelocity * firstAccent));

            if (lastStep >= 0 && lastStep != firstStep)
            {
                const float lastVelocity = velocities[(size_t)row][(size_t)lastStep].load();
                velocities[(size_t)row][(size_t)lastStep].store(
                    juce::jlimit(0.01f, 1.0f, lastVelocity * lastScale));
            }
        }
        repaint();
    }

    void applyPitchPhraseCenterAccents(float accentBoost)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || accentBoost <= 0.0f)
            return;

        accentBoost = juce::jlimit(1.0f, 2.0f, accentBoost);
        // Betont die Mitte jeder Tonhöhenphrase; bei gerader Notenzahl
        // erhalten beide mittleren Einsätze denselben Akzent.
        for (int row = 0; row < 24; ++row)
        {
            int activeCount = 0;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                    ++activeCount;

            if (activeCount < 3)
                continue;

            const int firstMiddleOrdinal = (activeCount - 1) / 2;
            const int lastMiddleOrdinal = activeCount / 2;
            int ordinal = 0;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    if (ordinal >= firstMiddleOrdinal && ordinal <= lastMiddleOrdinal)
                    {
                        const float current = velocities[(size_t)row][(size_t)step].load();
                        velocities[(size_t)row][(size_t)step].store(
                            juce::jlimit(0.01f, 1.0f, current * accentBoost));
                    }
                    ++ordinal;
                }
        }
        repaint();
    }


    void softenPitchPhraseInterior(float scale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(scale) || scale <= 0.0f)
            return;

        scale = juce::jlimit(0.01f, 1.0f, scale);
        // Lässt den ersten und letzten Einsatz stehen und nimmt den
        // dazwischenliegenden Noten einer Tonhöhenphrase etwas Energie.
        for (int row = 0; row < 24; ++row)
        {
            int firstStep = -1;
            int lastStep = -1;
            int activeCount = 0;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    if (firstStep < 0)
                        firstStep = step;
                    lastStep = step;
                    ++activeCount;
                }

            if (activeCount < 3 || firstStep < 0 || lastStep <= firstStep)
                continue;

            for (int step = firstStep + 1; step < lastStep; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = juce::jlimit(0.01f, 1.0f,
                        velocities[(size_t)row][(size_t)step].load());
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * scale));
                }
        }
        repaint();
    }

    void accentPitchPhraseReentries(float accentBoost)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || accentBoost <= 0.0f)
            return;

        accentBoost = juce::jlimit(1.0f, 2.0f, accentBoost);
        // Akzentuiert Einsätze, die nach mindestens einem freien Step erneut beginnen.
        for (int row = 0; row < 24; ++row)
        {
            int previousActiveStep = -1;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    if (previousActiveStep >= 0 && step - previousActiveStep > 1)
                    {
                        const float current = velocities[(size_t)row][(size_t)step].load();
                        velocities[(size_t)row][(size_t)step].store(
                            juce::jlimit(0.01f, 1.0f, current * accentBoost));
                    }
                    previousActiveStep = step;
                }
        }
        repaint();
    }

    void softenPitchPhrasePreGapNotes(float releaseScale)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(releaseScale) || releaseScale <= 0.0f)
            return;

        releaseScale = juce::jlimit(0.1f, 1.0f, releaseScale);
        // Nimmt der letzten Note vor einer Pause etwas Energie, damit der
        // Übergang in die Lücke pro Tonhöhe weicher wirkt.
        for (int row = 0; row < 24; ++row)
        {
            int previousActiveStep = -1;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    if (previousActiveStep >= 0 && step - previousActiveStep > 1)
                    {
                        const float current = juce::jlimit(0.01f, 1.0f,
                            velocities[(size_t)row][(size_t)previousActiveStep].load());
                        velocities[(size_t)row][(size_t)previousActiveStep].store(
                            juce::jlimit(0.01f, 1.0f, current * releaseScale));
                    }
                    previousActiveStep = step;
                }
        }
        repaint();
    }

    void accentPitchPhraseIsolatedNotes(float accentBoost)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || accentBoost <= 0.0f)
            return;

        accentBoost = juce::jlimit(1.0f, 2.0f, accentBoost);
        // Betont einzelne, nicht direkt an Nachbarn angrenzende Steps je Tonhöhe.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const bool hasPrevious = step > 0
                        && notes[(size_t)row][(size_t)(step - 1)].load();
                    const bool hasNext = step < 15
                        && notes[(size_t)row][(size_t)(step + 1)].load();
                    if (!hasPrevious && !hasNext)
                    {
                        const float current = velocities[(size_t)row][(size_t)step].load();
                        velocities[(size_t)row][(size_t)step].store(
                            juce::jlimit(0.01f, 1.0f, current * accentBoost));
                    }
                }
        repaint();
    }

    void applyPitchPhraseTailDecrescendo()
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        // Formt die letzten drei Einsätze jeder Tonhöhe als sanftes Decrescendo.
        for (int row = 0; row < 24; ++row)
        {
            int activeSteps[3] = { -1, -1, -1 };
            int activeCount = 0;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    activeSteps[0] = activeSteps[1];
                    activeSteps[1] = activeSteps[2];
                    activeSteps[2] = step;
                    ++activeCount;
                }

            if (activeCount < 4)
                continue;

            const float scales[3] = { 0.94f, 0.88f, 0.82f };
            for (int i = 0; i < 3; ++i)
            {
                const int step = activeSteps[i];
                if (step < 0)
                    continue;
                const float current = juce::jlimit(0.01f, 1.0f,
                    velocities[(size_t)row][(size_t)step].load());
                velocities[(size_t)row][(size_t)step].store(
                    juce::jlimit(0.01f, 1.0f, current * scales[i]));
            }
        }
        repaint();
    }

    void accentPitchPhraseLongGapReentries(float accentBoost)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || accentBoost <= 0.0f)
            return;

        accentBoost = juce::jlimit(1.0f, 2.0f, accentBoost);
        // Hebt neue Phrasenstarts hervor, wenn zuvor mindestens zwei Steps frei waren.
        for (int row = 0; row < 24; ++row)
        {
            int previousActiveStep = -1;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    if (previousActiveStep >= 0 && step - previousActiveStep >= 3)
                    {
                        const float current = velocities[(size_t)row][(size_t)step].load();
                        velocities[(size_t)row][(size_t)step].store(
                            juce::jlimit(0.01f, 1.0f, current * accentBoost));
                    }
                    previousActiveStep = step;
                }
        }
        repaint();
    }

    void accentSecondNotesOfAdjacentPairs(float accentBoost)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(accentBoost) || accentBoost <= 0.0f)
            return;

        accentBoost = juce::jlimit(1.0f, 2.0f, accentBoost);
        // Betont die zweite Note jedes nicht überlappenden Paars direkt
        // aufeinanderfolgender Steps; jede Tonhöhe wird separat ausgewertet.
        for (int row = 0; row < 24; ++row)
        {
            int step = 0;
            while (step < 15)
            {
                const bool firstActive = notes[(size_t)row][(size_t)step].load();
                const bool secondActive = notes[(size_t)row][(size_t)(step + 1)].load();
                if (firstActive && secondActive)
                {
                    const float current = velocities[(size_t)row][(size_t)(step + 1)].load();
                    velocities[(size_t)row][(size_t)(step + 1)].store(
                        juce::jlimit(0.01f, 1.0f, current * accentBoost));
                    step += 2;
                }
                else
                {
                    ++step;
                }
            }
        }
        repaint();
    }

    void accentGapLengthReentries(float boostPerEmptyStep, float maximumBoost)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(boostPerEmptyStep) || !std::isfinite(maximumBoost)
            || boostPerEmptyStep < 0.0f || maximumBoost < 1.0f)
            return;

        boostPerEmptyStep = juce::jlimit(0.0f, 0.20f, boostPerEmptyStep);
        maximumBoost = juce::jlimit(1.0f, 2.0f, maximumBoost);
        // Je länger die Pause vor einem Wiedereinsatz, desto stärker der Akzent.
        // Die Auswertung bleibt auf jede der 24 Tonhöhenreihen beschränkt.
        for (int row = 0; row < 24; ++row)
        {
            int previousActiveStep = -1;
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    if (previousActiveStep >= 0)
                    {
                        const int emptySteps = step - previousActiveStep - 1;
                        if (emptySteps > 0)
                        {
                            const float boost = juce::jmin(maximumBoost,
                                1.0f + boostPerEmptyStep * (float)emptySteps);
                            const float current = velocities[(size_t)row][(size_t)step].load();
                            velocities[(size_t)row][(size_t)step].store(
                                juce::jlimit(0.01f, 1.0f, current * boost));
                        }
                    }
                    previousActiveStep = step;
                }
        }
        repaint();
    }


    void compensateChordDensityVelocity(float reductionPerAdditionalNote, float maximumReduction)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(reductionPerAdditionalNote) || !std::isfinite(maximumReduction)
            || reductionPerAdditionalNote < 0.0f || maximumReduction < 0.0f)
            return;

        reductionPerAdditionalNote = juce::jlimit(0.0f, 0.10f, reductionPerAdditionalNote);
        maximumReduction = juce::jlimit(0.0f, 0.75f, maximumReduction);
        // Dichte Akkorde werden pro Step moderat zurückgenommen, damit
        // gleichzeitige Tonhöhen die Gesamt-Dynamik nicht unnötig aufaddieren.
        for (int step = 0; step < 16; ++step)
        {
            int simultaneousNotes = 0;
            for (int row = 0; row < 24; ++row)
                if (notes[(size_t)row][(size_t)step].load())
                    ++simultaneousNotes;

            if (simultaneousNotes < 2)
                continue;

            const float reduction = juce::jmin(maximumReduction,
                reductionPerAdditionalNote * (float)(simultaneousNotes - 1));
            const float scale = 1.0f - reduction;
            for (int row = 0; row < 24; ++row)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * scale));
                }
        }
        repaint();
    }

    void accentChordVoicingExtremes(float edgeBoost, float innerReduction)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(edgeBoost) || !std::isfinite(innerReduction)
            || edgeBoost < 0.0f || innerReduction < 0.0f)
            return;

        edgeBoost = juce::jlimit(0.0f, 0.50f, edgeBoost);
        innerReduction = juce::jlimit(0.0f, 0.50f, innerReduction);

        // In jedem Step werden bei Mehrklängen Außenstimmen hervorgehoben;
        // vorhandene Innenstimmen werden dezent zurückgenommen.
        for (int step = 0; step < 16; ++step)
        {
            int lowestRow = -1;
            int highestRow = -1;
            int noteCount = 0;
            for (int row = 0; row < 24; ++row)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    if (lowestRow < 0)
                        lowestRow = row;
                    highestRow = row;
                    ++noteCount;
                }

            if (noteCount < 2)
                continue;

            for (int row = 0; row < 24; ++row)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float factor = (row == lowestRow || row == highestRow)
                        ? (1.0f + edgeBoost) : (1.0f - innerReduction);
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * factor));
                }
        }
        repaint();
    }


    void accentChordBassAnchors(float boost)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(boost) || boost < 0.0f)
            return;

        boost = juce::jlimit(0.0f, 0.50f, boost);
        // Bei jedem Step wird nur die tiefste aktive Stimme eines Mehrklangs
        // als Bassanker betont; Einzelnoten und übrige Akkordstimmen bleiben gleich.
        for (int step = 0; step < 16; ++step)
        {
            int lowestRow = -1;
            int noteCount = 0;
            for (int row = 0; row < 24; ++row)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    if (lowestRow < 0)
                        lowestRow = row;
                    ++noteCount;
                }

            if (noteCount < 2 || lowestRow < 0)
                continue;

            const float current = velocities[(size_t)lowestRow][(size_t)step].load();
            velocities[(size_t)lowestRow][(size_t)step].store(
                juce::jlimit(0.01f, 1.0f, current * (1.0f + boost)));
        }
        repaint();
    }

    void accentChordMiddleVoices(float boost)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(boost) || boost < 0.0f)
            return;

        boost = juce::jlimit(0.0f, 0.50f, boost);
        // Bei ungerader Stimmenzahl wird die mittlere Stimme, bei gerader
        // Stimmenzahl werden beide mittleren Stimmen eines Akkords betont.
        for (int step = 0; step < 16; ++step)
        {
            int noteCount = 0;
            for (int row = 0; row < 24; ++row)
                if (notes[(size_t)row][(size_t)step].load())
                    ++noteCount;

            if (noteCount < 2)
                continue;

            const int firstMiddleVoice = (noteCount - 1) / 2;
            const int lastMiddleVoice = noteCount / 2;
            int voiceIndex = 0;
            for (int row = 0; row < 24; ++row)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    if (voiceIndex >= firstMiddleVoice && voiceIndex <= lastMiddleVoice)
                    {
                        const float current = velocities[(size_t)row][(size_t)step].load();
                        velocities[(size_t)row][(size_t)step].store(
                            juce::jlimit(0.01f, 1.0f, current * (1.0f + boost)));
                    }
                    ++voiceIndex;
                }
        }
        repaint();
    }

    void accentChordTopVoices(float boost)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(boost) || boost < 0.0f)
            return;

        boost = juce::jlimit(0.0f, 0.50f, boost);
        // Nur die höchste aktive Stimme jedes Steps mit mindestens zwei Noten betonen.
        for (int step = 0; step < 16; ++step)
        {
            int highestRow = -1;
            int noteCount = 0;
            for (int row = 0; row < 24; ++row)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    highestRow = row;
                    ++noteCount;
                }

            if (noteCount < 2 || highestRow < 0)
                continue;

            const float current = velocities[(size_t)highestRow][(size_t)step].load();
            velocities[(size_t)highestRow][(size_t)step].store(
                juce::jlimit(0.01f, 1.0f, current * (1.0f + boost)));
        }
        repaint();
    }

    void applyAscendingChordVoiceRise(float boostPerVoice, float maximumBoost)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(boostPerVoice) || !std::isfinite(maximumBoost)
            || boostPerVoice < 0.0f || maximumBoost < 0.0f)
            return;

        boostPerVoice = juce::jlimit(0.0f, 0.10f, boostPerVoice);
        maximumBoost = juce::jlimit(0.0f, 0.50f, maximumBoost);

        // Akkordstimmen werden von unten nach oben gezählt. Der tiefste Ton
        // bleibt unverändert; jede höhere Stimme erhält einen kleinen Zusatz.
        for (int step = 0; step < 16; ++step)
        {
            int voiceIndex = 0;
            int noteCount = 0;
            for (int row = 0; row < 24; ++row)
                if (notes[(size_t)row][(size_t)step].load())
                    ++noteCount;

            if (noteCount < 2)
                continue;

            for (int row = 0; row < 24; ++row)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float boost = juce::jmin(maximumBoost,
                        boostPerVoice * (float)voiceIndex);
                    if (boost > 0.0f)
                    {
                        const float current = velocities[(size_t)row][(size_t)step].load();
                        velocities[(size_t)row][(size_t)step].store(
                            juce::jlimit(0.01f, 1.0f, current * (1.0f + boost)));
                    }
                    ++voiceIndex;
                }
        }
        repaint();
    }

    void softenConsecutiveNoteRepeats(float reductionPerContinuation, float maximumReduction)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(reductionPerContinuation) || !std::isfinite(maximumReduction)
            || reductionPerContinuation < 0.0f || maximumReduction < 0.0f)
            return;

        reductionPerContinuation = juce::jlimit(0.0f, 0.20f, reductionPerContinuation);
        maximumReduction = juce::jlimit(0.0f, 0.75f, maximumReduction);
        // Aufeinanderfolgende Wiederholungen derselben Tonhöhe werden stufenweise
        // leiser; eine Pause setzt die Zählung für diese Tonhöhe zurück.
        for (int row = 0; row < 24; ++row)
        {
            int consecutiveCount = 0;
            for (int step = 0; step < 16; ++step)
            {
                if (!notes[(size_t)row][(size_t)step].load())
                {
                    consecutiveCount = 0;
                    continue;
                }

                ++consecutiveCount;
                if (consecutiveCount <= 1)
                    continue;

                const float reduction = juce::jmin(maximumReduction,
                    reductionPerContinuation * (float)(consecutiveCount - 1));
                const float current = velocities[(size_t)row][(size_t)step].load();
                velocities[(size_t)row][(size_t)step].store(
                    juce::jlimit(0.01f, 1.0f, current * (1.0f - reduction)));
            }
        }
        repaint();
    }

    void compressChordVelocitySpread(float compression)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(compression) || compression < 0.0f)
            return;

        compression = juce::jlimit(0.0f, 1.0f, compression);
        // Komprimiert nur die Velocity-Unterschiede innerhalb eines Steps.
        // Der Mittelwert des Akkords bleibt dabei erhalten.
        for (int step = 0; step < 16; ++step)
        {
            float velocitySum = 0.0f;
            int noteCount = 0;
            for (int row = 0; row < 24; ++row)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    velocitySum += velocities[(size_t)row][(size_t)step].load();
                    ++noteCount;
                }

            if (noteCount < 2)
                continue;

            const float meanVelocity = velocitySum / (float)noteCount;
            for (int row = 0; row < 24; ++row)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    const float compressed = meanVelocity + (current - meanVelocity) * (1.0f - compression);
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, compressed));
                }
        }
        repaint();
    }

    void expandChordVelocitySpread(float expansion)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(expansion) || expansion < 0.0f)
            return;

        expansion = juce::jlimit(0.0f, 1.0f, expansion);
        // Verstärkt nur die vorhandenen Velocity-Abstände innerhalb eines Akkords.
        // Der Mittelwert bleibt vor dem abschließenden Werte-Clamping erhalten.
        for (int step = 0; step < 16; ++step)
        {
            float velocitySum = 0.0f;
            int noteCount = 0;
            for (int row = 0; row < 24; ++row)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    velocitySum += velocities[(size_t)row][(size_t)step].load();
                    ++noteCount;
                }

            if (noteCount < 2)
                continue;

            const float meanVelocity = velocitySum / (float)noteCount;
            for (int row = 0; row < 24; ++row)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    const float expanded = meanVelocity + (current - meanVelocity) * (1.0f + expansion);
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, expanded));
                }
        }
        repaint();
    }

    void liftQuietNoteVelocities(float threshold, float liftAmount)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(threshold) || !std::isfinite(liftAmount)
            || threshold < 0.0f || liftAmount < 0.0f)
            return;

        threshold = juce::jlimit(0.01f, 1.0f, threshold);
        liftAmount = juce::jlimit(0.0f, 1.0f, liftAmount);
        // Leise aktive Noten werden einen Teil des Abstands zur Schwelle angehoben;
        // Noten oberhalb der Schwelle bleiben unverändert.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = juce::jlimit(0.01f, 1.0f,
                        velocities[(size_t)row][(size_t)step].load());
                    if (current < threshold)
                    {
                        const float lifted = current + (threshold - current) * liftAmount;
                        velocities[(size_t)row][(size_t)step].store(
                            juce::jlimit(0.01f, 1.0f, lifted));
                    }
                }
        repaint();
    }

    void applyNoteVelocityCurve(float gamma)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(gamma) || gamma <= 0.0f)
            return;

        bool changed = false;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = juce::jlimit(0.01f, 1.0f,
                        velocities[(size_t)row][(size_t)step].load());
                    const float curved = juce::jlimit(0.01f, 1.0f,
                        std::pow(current, gamma));
                    if (curved != current)
                    {
                        velocities[(size_t)row][(size_t)step].store(curved);
                        changed = true;
                    }
                }
        if (changed)
            repaint();
    }

    void clampNoteVelocityRange(float minimumVelocity, float maximumVelocity)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(minimumVelocity) || !std::isfinite(maximumVelocity)
            || minimumVelocity > maximumVelocity)
            return;

        minimumVelocity = juce::jlimit(0.01f, 1.0f, minimumVelocity);
        maximumVelocity = juce::jlimit(minimumVelocity, 1.0f, maximumVelocity);
        bool changed = false;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = juce::jlimit(0.01f, 1.0f,
                        velocities[(size_t)row][(size_t)step].load());
                    const float limited = juce::jlimit(minimumVelocity, maximumVelocity, current);
                    if (limited != current)
                    {
                        velocities[(size_t)row][(size_t)step].store(limited);
                        changed = true;
                    }
                }
        if (changed)
            repaint();
    }

    void compressNoteVelocityDynamics(float ratio)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(ratio) || ratio < 0.0f)
            return;

        ratio = juce::jlimit(0.0f, 2.0f, ratio);
        float total = 0.0f;
        int count = 0;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    total += juce::jlimit(0.01f, 1.0f,
                        velocities[(size_t)row][(size_t)step].load());
                    ++count;
                }

        if (count == 0)
            return;

        const float mean = total / (float)count;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    const float compressed = mean + (current - mean) * ratio;
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, compressed));
                }
        repaint();
    }

    void normalizeNoteVelocityMean(float targetMean)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (!std::isfinite(targetMean))
            return;

        targetMean = juce::jlimit(0.01f, 1.0f, targetMean);
        float total = 0.0f;
        int count = 0;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    total += juce::jlimit(0.01f, 1.0f,
                        velocities[(size_t)row][(size_t)step].load());
                    ++count;
                }

        if (count == 0 || total <= 0.0f)
            return;

        // Skaliert alle aktiven Noten auf eine Ziel-Durchschnittsvelocity.
        // Relative Dynamikverhältnisse bleiben erhalten, soweit das 0.01-1.0-Limit es erlaubt.
        const float scale = targetMean / (total / (float)count);
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const float current = velocities[(size_t)row][(size_t)step].load();
                    velocities[(size_t)row][(size_t)step].store(
                        juce::jlimit(0.01f, 1.0f, current * scale));
                }
        repaint();
    }

    void mirrorMelodyVertically()
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        int lowestRow = 24;
        int highestRow = -1;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    lowestRow = juce::jmin(lowestRow, row);
                    highestRow = juce::jmax(highestRow, row);
                }

        if (highestRow < 0 || lowestRow == highestRow)
            return;

        std::array<std::array<bool, 16>, 24> noteSnapshot {};
        std::array<std::array<float, 16>, 24> velocitySnapshot {};
        std::array<std::array<float, 16>, 24> lengthSnapshot {};
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
            {
                noteSnapshot[(size_t)row][(size_t)step] = notes[(size_t)row][(size_t)step].load();
                velocitySnapshot[(size_t)row][(size_t)step] = velocities[(size_t)row][(size_t)step].load();
                lengthSnapshot[(size_t)row][(size_t)step] = noteLengths[(size_t)row][(size_t)step].load();
            }

        // Spiegelt die Tonhöhen um die Mitte des tatsächlich belegten Tonumfangs.
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
            {
                notes[(size_t)row][(size_t)step].store(false);
                velocities[(size_t)row][(size_t)step].store(0.8f);
                noteLengths[(size_t)row][(size_t)step].store(1.0f);
            }

        for (int row = lowestRow; row <= highestRow; ++row)
        {
            const int destinationRow = lowestRow + highestRow - row;
            for (int step = 0; step < 16; ++step)
                if (noteSnapshot[(size_t)row][(size_t)step])
                {
                    notes[(size_t)destinationRow][(size_t)step].store(true);
                    velocities[(size_t)destinationRow][(size_t)step].store(
                        velocitySnapshot[(size_t)row][(size_t)step]);
                    noteLengths[(size_t)destinationRow][(size_t)step].store(
                        juce::jmin(lengthSnapshot[(size_t)row][(size_t)step], (float)(16 - step)));
                }
        }
        repaint();
    }

    void reverseNotesBySteps()
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 8; ++step)
            {
                const int opposite = 15 - step;
                const bool leftNote = notes[(size_t)row][(size_t)step].load();
                const bool rightNote = notes[(size_t)row][(size_t)opposite].load();
                const float leftVelocity = velocities[(size_t)row][(size_t)step].load();
                const float rightVelocity = velocities[(size_t)row][(size_t)opposite].load();
                const float leftLength = noteLengths[(size_t)row][(size_t)step].load();
                const float rightLength = noteLengths[(size_t)row][(size_t)opposite].load();
                notes[(size_t)row][(size_t)step].store(rightNote);
                notes[(size_t)row][(size_t)opposite].store(leftNote);
                velocities[(size_t)row][(size_t)step].store(rightVelocity);
                velocities[(size_t)row][(size_t)opposite].store(leftVelocity);
                noteLengths[(size_t)row][(size_t)step].store(rightNote
                    ? juce::jmin(rightLength, (float)(16 - step)) : 1.0f);
                noteLengths[(size_t)row][(size_t)opposite].store(leftNote
                    ? juce::jmin(leftLength, (float)(16 - opposite)) : 1.0f);
            }
        repaint();
    }

    void duplicateNotesByOctave(int semitones)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        if (semitones == 0)
            return;

        std::array<std::array<bool, 16>, 24> noteSnapshot {};
        std::array<std::array<float, 16>, 24> velocitySnapshot {};
        std::array<std::array<float, 16>, 24> lengthSnapshot {};
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
            {
                noteSnapshot[(size_t)row][(size_t)step] = notes[(size_t)row][(size_t)step].load();
                velocitySnapshot[(size_t)row][(size_t)step] = velocities[(size_t)row][(size_t)step].load();
                lengthSnapshot[(size_t)row][(size_t)step] = noteLengths[(size_t)row][(size_t)step].load();
            }

        // Ergänzt Oktav-Doubles, ohne Originalnoten oder bereits belegte Ziele zu überschreiben.
        for (int row = 0; row < 24; ++row)
        {
            const int destinationRow = row - semitones;
            if (destinationRow < 0 || destinationRow >= 24)
                continue;

            for (int step = 0; step < 16; ++step)
                if (noteSnapshot[(size_t)row][(size_t)step]
                    && !noteSnapshot[(size_t)destinationRow][(size_t)step])
                {
                    notes[(size_t)destinationRow][(size_t)step].store(true);
                    velocities[(size_t)destinationRow][(size_t)step].store(
                        velocitySnapshot[(size_t)row][(size_t)step]);
                    noteLengths[(size_t)destinationRow][(size_t)step].store(
                        juce::jmin(lengthSnapshot[(size_t)row][(size_t)step], (float)(16 - step)));
                }
        }
        repaint();
    }

    int arpeggiateChords(int stepSpacing = 1, int directionMode = 0)
    {
        recordUndoState(); // Ein Snapshot pro Bearbeitungsschritt

        stepSpacing = juce::jlimit(1, 4, stepSpacing);
        directionMode = juce::jlimit(0, 2, directionMode);
        std::array<std::array<bool, 16>, 24> noteSnapshot {};
        std::array<std::array<float, 16>, 24> velocitySnapshot {};
        std::array<std::array<float, 16>, 24> lengthSnapshot {};
        std::array<std::array<bool, 16>, 24> resultNotes {};
        std::array<std::array<float, 16>, 24> resultVelocities {};
        std::array<std::array<float, 16>, 24> resultLengths {};
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
            {
                noteSnapshot[(size_t)row][(size_t)step] = notes[(size_t)row][(size_t)step].load();
                velocitySnapshot[(size_t)row][(size_t)step] = velocities[(size_t)row][(size_t)step].load();
                lengthSnapshot[(size_t)row][(size_t)step] = noteLengths[(size_t)row][(size_t)step].load();
                resultNotes[(size_t)row][(size_t)step] = noteSnapshot[(size_t)row][(size_t)step];
                resultVelocities[(size_t)row][(size_t)step] = velocitySnapshot[(size_t)row][(size_t)step];
                resultLengths[(size_t)row][(size_t)step] = lengthSnapshot[(size_t)row][(size_t)step];
            }

        int convertedChords = 0;
        for (int step = 0; step < 16; ++step)
        {
            std::array<int, 24> chordRows {};
            int chordSize = 0;
            for (int row = 23; row >= 0; --row)
                if (noteSnapshot[(size_t)row][(size_t)step])
                    chordRows[(size_t)chordSize++] = row;

            if (chordSize < 2)
                continue;

            ++convertedChords;
            for (int i = 0; i < chordSize; ++i)
            {
                // 0 = aufwärts, 1 = abwärts, 2 = pro Akkordschritt abwechselnd.
                const bool reverseOrder = directionMode == 1
                    || (directionMode == 2 && (step % 2) != 0);
                const int orderedIndex = reverseOrder ? chordSize - 1 - i : i;
                const int row = chordRows[(size_t)i];
                resultNotes[(size_t)row][(size_t)step] = false;
                const int destinationStep = (step + orderedIndex * stepSpacing) % 16;
                resultNotes[(size_t)row][(size_t)destinationStep] = true;
                resultVelocities[(size_t)row][(size_t)destinationStep] =
                    juce::jmax(resultVelocities[(size_t)row][(size_t)destinationStep],
                               velocitySnapshot[(size_t)row][(size_t)step]);
                resultLengths[(size_t)row][(size_t)destinationStep] =
                    juce::jmin(lengthSnapshot[(size_t)row][(size_t)step],
                               (float)(16 - destinationStep));
            }
        }

        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
            {
                notes[(size_t)row][(size_t)step].store(resultNotes[(size_t)row][(size_t)step]);
                velocities[(size_t)row][(size_t)step].store(resultVelocities[(size_t)row][(size_t)step]);
                noteLengths[(size_t)row][(size_t)step].store(resultNotes[(size_t)row][(size_t)step]
                    ? juce::jmax(0.25f, resultLengths[(size_t)row][(size_t)step]) : 1.0f);
            }
        repaint();
        return convertedChords;
    }


    bool undo()
    {
        if (undoHistory.empty()) return false;
        redoHistory.push_back(captureSnapshot());
        restoreSnapshot(undoHistory.back());
        undoHistory.pop_back();
        repaint();
        return true;
    }

    bool redo()
    {
        if (redoHistory.empty()) return false;
        undoHistory.push_back(captureSnapshot());
        restoreSnapshot(redoHistory.back());
        redoHistory.pop_back();
        repaint();
        return true;
    }

    void clearUndoHistory()
    {
        undoHistory.clear();
        redoHistory.clear();
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds();
        g.fillAll(juce::Colour(0xff171d27));
        g.setColour(juce::Colour(0xff79dca5));
        g.setFont(juce::Font(15.0f, juce::Font::bold));
        g.drawText("PIANO ROLL  |  MIDI NOTES 48–71  |  CTRL+Z UNDO  CTRL+Y REDO", bounds.removeFromTop(24),
                   juce::Justification::centredLeft);

        const int labelWidth = 44;
        const int headerHeight = 18;
        auto grid = getLocalBounds().withTrimmedTop(24).reduced(1);
        auto labels = grid.removeFromLeft(labelWidth);
        auto header = grid.removeFromTop(headerHeight);
        const float cellWidth = (float)grid.getWidth() / 16.0f;
        const float cellHeight = (float)grid.getHeight() / 24.0f;

        g.setFont(juce::Font(10.0f));
        for (int step = 0; step < 16; ++step)
        {
            const int x = header.getX() + (int)std::round(step * cellWidth);
            g.setColour(step % 4 == 0 ? juce::Colour(0xff465365) : juce::Colour(0xff303a49));
            g.drawText(juce::String(step + 1), x, header.getY(),
                       juce::jmax(1, (int)std::ceil(cellWidth)), header.getHeight(),
                       juce::Justification::centred);
        }

        for (int row = 0; row < 24; ++row)
        {
            const int y = grid.getY() + (int)std::round(row * cellHeight);
            const int midiNote = 71 - row;
            const juce::String noteName = juce::MidiMessage::getMidiNoteName(midiNote, true, true, 3);
            g.setColour(midiNote % 12 == 0 ? juce::Colour(0xffc5d2df) : juce::Colour(0xff8996a6));
            g.drawText(noteName, labels.getX(), y, labelWidth - 4,
                       juce::jmax(1, (int)std::ceil(cellHeight)), juce::Justification::centredRight);
            for (int step = 0; step < 16; ++step)
            {
                const int x = grid.getX() + (int)std::round(step * cellWidth);
                const int w = juce::jmax(1, (int)std::ceil(cellWidth));
                const int h = juce::jmax(1, (int)std::ceil(cellHeight));
                const bool active = notes[(size_t)row][(size_t)step].load();
                const bool blackKey = (midiNote % 12 == 1 || midiNote % 12 == 3
                    || midiNote % 12 == 6 || midiNote % 12 == 8 || midiNote % 12 == 10);
                g.setColour(blackKey ? juce::Colour(0xff202936) : juce::Colour(0xff293443));
                g.fillRect(x + 1, y + 1, w - 2, h - 2);
                g.setColour(step % 4 == 0 ? juce::Colour(0xff596779) : juce::Colour(0xff3a4655));
                g.drawRect(x, y, w, h, 1);
            }
        }

        // Noten nach dem Raster zeichnen, damit längere Noten über Zellgrenzen sichtbar bleiben.
        for (int row = 0; row < 24; ++row)
        {
            const int y = grid.getY() + (int)std::round(row * cellHeight);
            const int h = juce::jmax(1, (int)std::ceil(cellHeight));
            for (int step = 0; step < 16; ++step)
                if (notes[(size_t)row][(size_t)step].load())
                {
                    const int x = grid.getX() + (int)std::round(step * cellWidth);
                    const float velocity = velocities[(size_t)row][(size_t)step].load();
                    const float length = juce::jlimit(0.25f, (float)(16 - step),
                        noteLengths[(size_t)row][(size_t)step].load());
                    const float noteWidth = juce::jmax(3.0f, cellWidth * length - 3.0f);
                    const float visibleWidth = juce::jmin(noteWidth, (float)(grid.getRight() - x - 2));
                    g.setColour(juce::Colour(0xff49c58a).withAlpha(0.35f + velocity * 0.65f));
                    g.fillRoundedRectangle((float)x + 2.0f, (float)y + 2.0f,
                        visibleWidth, (float)juce::jmax(1, h - 4), 3.0f);
                    const float handleX = (float)x + 2.0f + visibleWidth;
                    g.setColour(juce::Colour(0xffd5ffe8).withAlpha(0.85f));
                    g.drawVerticalLine((int)handleX - 2, (float)y + 4.0f, (float)(y + h - 4));
                }
        }
    }

    void mouseDown(const juce::MouseEvent& event) override
    {
        grabKeyboardFocus();
        const auto cell = cellAt(event.position);
        if (cell.x < 0 || cell.y < 0)
            return;

        auto grid = getGridBounds();
        const float cellWidth = (float)grid.getWidth() / 16.0f;
        // Am rechten Notenrand ziehen, um die individuelle Länge zu ändern.
        for (int candidate = 0; candidate < 16; ++candidate)
            if (notes[(size_t)cell.y][(size_t)candidate].load())
            {
                const float noteStart = (float)grid.getX() + (float)candidate * cellWidth;
                const float noteEnd = noteStart + cellWidth
                    * getNoteLength(cell.y, candidate);
                if (std::abs(event.position.x - noteEnd) <= 8.0f)
                {
                    recordUndoState();
                    resizingNote = true;
                    resizingRow = cell.y;
                    resizingStep = candidate;
                    resizeStartX = noteStart;
                    resizeCellWidth = cellWidth;
                    return;
                }
            }

        recordUndoState();
        auto& active = notes[(size_t)cell.y][(size_t)cell.x];
        const bool next = !active.load();
        active.store(next);
        if (next)
        {
            velocities[(size_t)cell.y][(size_t)cell.x].store(0.8f);
            noteLengths[(size_t)cell.y][(size_t)cell.x].store(1.0f);
        }
        repaint();
    }

    void mouseDrag(const juce::MouseEvent& event) override
    {

        if (!resizingNote || resizingRow < 0 || resizingStep < 0 || resizeCellWidth <= 0.0f)
            return;

        const float rawLength = (event.position.x - resizeStartX) / resizeCellWidth;
        float maxLength = (float)(16 - resizingStep);
        for (int step = resizingStep + 1; step < 16; ++step)
            if (notes[(size_t)resizingRow][(size_t)step].load())
            {
                maxLength = (float)(step - resizingStep);
                break;
            }
        noteLengths[(size_t)resizingRow][(size_t)resizingStep].store(
            juce::jlimit(0.25f, maxLength, rawLength));
        repaint();
    }

    void mouseUp(const juce::MouseEvent&) override
    {

        resizingNote = false;
        resizingRow = resizingStep = -1;
    }

    void mouseWheelMove(const juce::MouseEvent& event,
                        const juce::MouseWheelDetails& wheel) override
    {

        const auto cell = cellAt(event.position);
        if (cell.x >= 0 && cell.y >= 0
            && notes[(size_t)cell.y][(size_t)cell.x].load())
        {
            recordUndoState();
            auto& velocity = velocities[(size_t)cell.y][(size_t)cell.x];
            velocity.store(juce::jlimit(0.05f, 1.0f,
                velocity.load() + wheel.deltaY * 0.1f));
            repaint();
        }
    }

    bool keyPressed(const juce::KeyPress& key) override
    {
        const auto mods = key.getModifiers();
        if (!mods.isCommandDown() && !mods.isCtrlDown()) return false;
        const auto ch = key.getTextCharacter();
        if (ch == 'z' || ch == 'Z') return mods.isShiftDown() ? redo() : undo();
        if (ch == 'y' || ch == 'Y') return redo();
        return false;
    }

private:
    struct Snapshot
    {
        std::array<std::array<bool, 16>, 24> active {};
        std::array<std::array<float, 16>, 24> velocity {};
        std::array<std::array<float, 16>, 24> length {};
    };

    Snapshot captureSnapshot() const
    {
        Snapshot snapshot;
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
            {
                snapshot.active[(size_t)row][(size_t)step] = notes[(size_t)row][(size_t)step].load();
                snapshot.velocity[(size_t)row][(size_t)step] = velocities[(size_t)row][(size_t)step].load();
                snapshot.length[(size_t)row][(size_t)step] = noteLengths[(size_t)row][(size_t)step].load();
            }
        return snapshot;
    }

    void restoreSnapshot(const Snapshot& snapshot)
    {
        for (int row = 0; row < 24; ++row)
            for (int step = 0; step < 16; ++step)
            {
                notes[(size_t)row][(size_t)step].store(snapshot.active[(size_t)row][(size_t)step]);
                velocities[(size_t)row][(size_t)step].store(snapshot.velocity[(size_t)row][(size_t)step]);
                noteLengths[(size_t)row][(size_t)step].store(snapshot.length[(size_t)row][(size_t)step]);
            }
    }

    void recordUndoState()
    {
        undoHistory.push_back(captureSnapshot());
        if (undoHistory.size() > 128) undoHistory.erase(undoHistory.begin());
        redoHistory.clear();
    }

    juce::Rectangle<int> getGridBounds() const
    {
        auto grid = getLocalBounds().withTrimmedTop(24).reduced(1);
        grid.removeFromLeft(44);
        grid.removeFromTop(18);
        return grid;
    }

    juce::Point<int> cellAt(juce::Point<float> position) const
    {
        auto grid = getGridBounds();
        const int gridX = grid.getX();
        const int gridY = grid.getY();
        const int gridWidth = grid.getWidth();
        const int gridHeight = grid.getHeight();
        if (position.x < gridX || position.y < gridY
            || position.x >= gridX + gridWidth || position.y >= gridY + gridHeight)
            return { -1, -1 };
        const int step = juce::jlimit(0, 15,
            (int)((position.x - (float)gridX) / (float)gridWidth * 16.0f));
        const int row = juce::jlimit(0, 23,
            (int)((position.y - (float)gridY) / (float)gridHeight * 24.0f));
        return { step, row };
    }

    std::array<std::array<std::atomic<bool>, 16>, 24> notes {};
    std::array<std::array<std::atomic<float>, 16>, 24> velocities {};
    std::array<std::array<std::atomic<float>, 16>, 24> noteLengths {};
    std::vector<Snapshot> undoHistory;
    std::vector<Snapshot> redoHistory;
    bool resizingNote = false;
    int resizingRow = -1;
    int resizingStep = -1;
    float resizeStartX = 0.0f;
    float resizeCellWidth = 0.0f;
};

class MasterAutomationComponent : public juce::Component
{
public:
    MasterAutomationComponent()
    {
        for (auto& point : points)
            point.store(1.0f);
// //         setTooltip("Master-Volume-Automation: Punkte anklicken oder ziehen; rechtsklicken setzt einen Punkt zurück; Doppelklick setzt die gesamte Kurve auf 100 %; Ctrl+Shift+Alt+F5 glättet; F6 setzt auf 100 %; F7 normalisiert den Wertebereich auf 0–100 %; F8 quantisiert auf 10-%-Schritte; F9 kehrt die Kurve um; F10 verschiebt sie zyklisch um einen Step; F11 erhöht den Kurvenkontrast; F12 schaltet Linear/ Smooth um; F13 glättet die Kurve auf ihren aktuellen Mittelwert; F14 reduziert den Kurvenkontrast; F15 glättet die Kurve in zwei Durchläufen stärker; Ctrl+Shift+Alt+; setzt alle Punkte auf den Median der bisherigen Kurve; Ctrl+Shift+Alt+F16 verschiebt die Kurve um acht Steps (halber Zyklus); Ctrl+Shift+Alt+Q quantisiert auf 5-%-Schritte; Ctrl+Shift+Alt+] spiegelt die Kurvenabweichungen am Mittelwert; Ctrl+Shift+Alt+F17 hebt die Kurve zu 25 % Richtung 100 % an; Ctrl+Shift+Alt+F18 formt die Kurve mit Smoothstep; Ctrl+Shift+Alt+F19 senkt alle Werte proportional um 10 %; Ctrl+Shift+Alt+F20 invertiert alle Werte (0↔100 %); Ctrl+Shift+Alt+F21 komprimiert den Kurvenkontrast um 25 %; Ctrl+Shift+Alt+F22 wendet eine Power-Kennlinie mit Exponent 1,5 an; Ctrl+Shift+Alt+F23 wendet ein weiches Sinus-Easing an; Ctrl+Shift+Alt+F24 wendet eine kubische Ease-in-out-S-Kurve an; Ctrl+Shift+Alt+! wendet eine normierte logistische S-Kurve an; Ctrl+Shift+Alt+[ wendet eine exponentielle Ease-out-Kennlinie an; Ctrl+Shift+Alt+} wendet quintisches Smootherstep an; Ctrl+Shift+Alt+~ wendet quadratisches Ease-in an; Ctrl+Shift+Alt+& wendet quadratisches Ease-out an; Ctrl+Shift+Alt+% wendet kubisches Ease-in mit ausgeprägt langsamem Start an; Ctrl+Shift+Alt+^ wendet kubisches Ease-out mit sanfter Annäherung an 100 % an; Ctrl+Shift+Alt+\\ wendet symmetrisches Kosinus-Easing an; Ctrl+Shift+Alt+` quantisiert auf 25-%-Schritte; Ctrl+Shift+Alt+C kopiert die Master-Automationskurve; Ctrl+Shift+Alt+V fügt die zuletzt kopierte Kurve ein; Ctrl+Shift+Alt+< kehrt die zeitliche Reihenfolge der Kurve um");
    }

    bool undo()
    {
        if (undoHistory.empty()) return false;
        redoHistory.push_back(captureSnapshot());
        restoreSnapshot(undoHistory.back());
        undoHistory.pop_back();
        return true;
    }

    bool redo()
    {
        if (redoHistory.empty()) return false;
        undoHistory.push_back(captureSnapshot());
        restoreSnapshot(redoHistory.back());
        redoHistory.pop_back();
        return true;
    }

    bool keyPressed(const juce::KeyPress& key) override
    {
        const auto mods = key.getModifiers();
        if (!mods.isCtrlDown() || mods.isAltDown()) return false;
        const auto* focused = juce::Component::getCurrentlyFocusedComponent();
        if (dynamic_cast<const juce::TextEditor*>(focused) != nullptr) return false;
        const int code = key.getKeyCode();
        const auto ch = key.getTextCharacter();
        const bool z = code == 'Z' || code == 'z' || ch == 'z' || ch == 'Z';
        const bool y = code == 'Y' || code == 'y' || ch == 'y' || ch == 'Y';
        if (z && mods.isShiftDown()) return redo();
        if (z) return undo();
        if (y) return redo();
        return false;
    }

    void setSmoothInterpolation(bool shouldBeSmooth)
    {
        smoothInterpolation.store(shouldBeSmooth);
        repaint();
    }

    bool isSmoothInterpolation() const { return smoothInterpolation.load(); }

    float getGainAtPosition(float position, bool useSmoothInterpolation) const
    {
        const float wrapped = juce::jlimit(0.0f, 15.999f, position);
        const int index = (int)wrapped;
        const int next = (index + 1) % 16;
        const float t = wrapped - (float)index;
        const float p1 = points[(size_t)index].load();
        const float p2 = points[(size_t)next].load();
        if (!useSmoothInterpolation)
            return juce::jlimit(0.0f, 1.0f, p1 + (p2 - p1) * t);

        // Zyklische Catmull-Rom-Interpolation für weichere Übergänge.
        const float p0 = points[(size_t)((index + 15) % 16)].load();
        const float p3 = points[(size_t)((index + 2) % 16)].load();
        const float t2 = t * t;
        const float t3 = t2 * t;
        const float value = 0.5f * ((2.0f * p1)
            + (-p0 + p2) * t
            + (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * t2
            + (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * t3);
        return juce::jlimit(0.0f, 1.0f, value);
    }

    void applyPreset(int preset)
    {
        recordUndoState();
        for (int i = 0; i < 16; ++i)
        {
            float value = 1.0f;
            if (preset == 1) // Fade in
                value = (float)i / 15.0f;
            else if (preset == 2) // Fade out
                value = 1.0f - (float)i / 15.0f;
            else if (preset == 3) // Pump
                value = (i % 4 == 0 || i % 4 == 1) ? 1.0f : 0.35f;
            else if (preset == 4) // Invert current curve
                value = 1.0f - points[(size_t)i].load();
            points[(size_t)i].store(value);
        }
        repaint();
    }

    bool normalizeCurve()
    {
        recordUndoState();
        float minimum = 1.0f;
        float maximum = 0.0f;
        for (const auto& point : points)
        {
            const float value = point.load();
            minimum = juce::jmin(minimum, value);
            maximum = juce::jmax(maximum, value);
        }

        const float range = maximum - minimum;
        if (range < 0.0001f)
            return false;

        for (auto& point : points)
            point.store(juce::jlimit(0.0f, 1.0f, (point.load() - minimum) / range));
        repaint();
        return true;
    }

    void flattenCurveToAverage()
    {
        recordUndoState();
        float average = 0.0f;
        for (const auto& point : points)
            average += point.load();
        average /= 16.0f;
        average = juce::jlimit(0.0f, 1.0f, average);
        for (auto& point : points)
            point.store(average);
        repaint();
    }

    void reverseCurveTime()
    {
        recordUndoState();
        // Kehrt die zeitliche Reihenfolge der 16 Automationspunkte um.
        std::array<float, 16> reversed {};
        for (int i = 0; i < 16; ++i)
            reversed[(size_t)i] = points[(size_t)(15 - i)].load();
        for (int i = 0; i < 16; ++i)
            points[(size_t)i].store(reversed[(size_t)i]);
        repaint();
    }

    void rotateCurveHalfCycle()
    {
        recordUndoState();
        // Verschiebt jeden Punkt um acht Steps; die zyklische Form bleibt erhalten.
        std::array<float, 16> rotated {};
        for (int i = 0; i < 16; ++i)
            rotated[(size_t)i] = points[(size_t)((i + 8) % 16)].load();
        for (int i = 0; i < 16; ++i)
            points[(size_t)i].store(rotated[(size_t)i]);
        repaint();
    }

    void flattenCurveToMedian()
    {
        recordUndoState();
        // Robuster Zentralwert: Ausreißer beeinflussen den Zielwert weniger als beim Mittelwert.
        std::array<float, 16> sortedValues {};
        for (int i = 0; i < 16; ++i)
            sortedValues[(size_t)i] = points[(size_t)i].load();

        // Kleine feste Einfügesortierung vermeidet zusätzliche Abhängigkeiten.
        for (int i = 1; i < 16; ++i)
        {
            const float value = sortedValues[(size_t)i];
            int j = i - 1;
            while (j >= 0 && sortedValues[(size_t)j] > value)
            {
                sortedValues[(size_t)(j + 1)] = sortedValues[(size_t)j];
                --j;
            }
            sortedValues[(size_t)(j + 1)] = value;
        }

        const float median = juce::jlimit(0.0f, 1.0f,
            0.5f * (sortedValues[7] + sortedValues[8]));
        for (auto& point : points)
            point.store(median);
        repaint();
    }

    void softenCurve()
    {
        recordUndoState();
        // Zyklische Glättung: Nachbarwerte fließen sanft in jeden Punkt ein.
        std::array<float, 16> softened {};
        for (int i = 0; i < 16; ++i)
        {
            const float previous = points[(size_t)((i + 15) % 16)].load();
            const float current = points[(size_t)i].load();
            const float next = points[(size_t)((i + 1) % 16)].load();
            softened[(size_t)i] = juce::jlimit(0.0f, 1.0f,
                previous * 0.25f + current * 0.5f + next * 0.25f);
        }
        for (int i = 0; i < 16; ++i)
            points[(size_t)i].store(softened[(size_t)i]);
        repaint();
    }

    void smoothCurveRepeated(int passes)
    {
        recordUndoState();
        // Mehrfaches zyklisches Glätten für deutlich ruhigere Übergänge.
        const int safePasses = juce::jlimit(1, 8, passes);
        std::array<float, 16> currentValues {};
        std::array<float, 16> nextValues {};
        for (int i = 0; i < 16; ++i)
            currentValues[(size_t)i] = points[(size_t)i].load();

        for (int pass = 0; pass < safePasses; ++pass)
        {
            for (int i = 0; i < 16; ++i)
            {
                const float previous = currentValues[(size_t)((i + 15) % 16)];
                const float current = currentValues[(size_t)i];
                const float next = currentValues[(size_t)((i + 1) % 16)];
                nextValues[(size_t)i] = juce::jlimit(0.0f, 1.0f,
                    previous * 0.25f + current * 0.5f + next * 0.25f);
            }
            currentValues = nextValues;
        }

        for (int i = 0; i < 16; ++i)
            points[(size_t)i].store(currentValues[(size_t)i]);
        repaint();
    }

    void quantizeCurve(int divisions = 10)
    {
        recordUndoState();
        const int safeDivisions = juce::jmax(1, divisions);
        for (auto& point : points)
        {
            const float value = juce::jlimit(0.0f, 1.0f, point.load());
            const float quantized = std::round(value * (float)safeDivisions)
                                    / (float)safeDivisions;
            point.store(juce::jlimit(0.0f, 1.0f, quantized));
        }
        repaint();
    }

    void blendCurveTowardUnity(float amount)
    {
        recordUndoState();
        // Mischt jeden Punkt anteilig in Richtung 100 %, ohne die Kurvenform umzukehren.
        const float blend = juce::jlimit(0.0f, 1.0f, amount);
        for (auto& point : points)
        {
            const float current = juce::jlimit(0.0f, 1.0f, point.load());
            point.store(juce::jlimit(0.0f, 1.0f,
                current + (1.0f - current) * blend));
        }
        repaint();
    }

    void attenuateCurve(float amount)
    {
        recordUndoState();
        // Senkt alle Automationswerte proportional; die Kurvenform bleibt erhalten.
        const float attenuation = juce::jlimit(0.0f, 1.0f, amount);
        for (auto& point : points)
        {
            const float current = juce::jlimit(0.0f, 1.0f, point.load());
            point.store(juce::jlimit(0.0f, 1.0f, current * (1.0f - attenuation)));
        }
        repaint();
    }

    void invertCurveValues()
    {
        recordUndoState();
        // Kehrt jeden Automationswert um: 0 % wird 100 % und umgekehrt.
        for (auto& point : points)
        {
            const float current = juce::jlimit(0.0f, 1.0f, point.load());
            point.store(1.0f - current);
        }
        repaint();
    }

    void compressCurveContrast(float factor)
    {
        recordUndoState();
        // Zieht alle Werte zum Mittelpunkt (50 %), ohne den Kurvenverlauf umzukehren.
        const float safeFactor = juce::jlimit(0.0f, 1.0f, factor);
        for (auto& point : points)
        {
            const float current = juce::jlimit(0.0f, 1.0f, point.load());
            point.store(juce::jlimit(0.0f, 1.0f, 0.5f + (current - 0.5f) * safeFactor));
        }
        repaint();
    }

    void applyPowerCurve(float exponent)
    {
        recordUndoState();
        // Nichtlineare Kennlinie: Endpunkte bleiben erhalten, Zwischenwerte werden geformt.
        const float safeExponent = juce::jlimit(0.1f, 4.0f, exponent);
        for (auto& point : points)
        {
            const float value = juce::jlimit(0.0f, 1.0f, point.load());
            point.store(juce::jlimit(0.0f, 1.0f, std::pow(value, safeExponent)));
        }
        repaint();
    }

    void applySineEaseCurve()
    {
        recordUndoState();
        // Sinus-Easing hebt Zwischenwerte weich an; 0 und 100 % bleiben erhalten.
        constexpr float halfPi = 1.57079632679f;
        for (auto& point : points)
        {
            const float value = juce::jlimit(0.0f, 1.0f, point.load());
            const float shaped = std::sin(value * halfPi);
            point.store(juce::jlimit(0.0f, 1.0f, shaped));
        }
        repaint();
    }

    void applyCosineEaseInOutCurve()
    {
        recordUndoState();
        // Kosinus-Easing: sanfter Start und Abschluss mit symmetrischem Verlauf.
        constexpr float pi = 3.14159265359f;
        for (auto& point : points)
        {
            const float value = juce::jlimit(0.0f, 1.0f, point.load());
            const float shaped = 0.5f - 0.5f * std::cos(pi * value);
            point.store(juce::jlimit(0.0f, 1.0f, shaped));
        }
        repaint();
    }

    void applyCubicEaseInOutCurve()
    {
        recordUndoState();
        // Symmetrische kubische S-Kurve: langsamer Start und Abschluss, Mitte bleibt bei 50 %.
        for (auto& point : points)
        {
            const float value = juce::jlimit(0.0f, 1.0f, point.load());
            const float shaped = value < 0.5f
                ? 4.0f * value * value * value
                : 1.0f - std::pow(-2.0f * value + 2.0f, 3.0f) * 0.5f;
            point.store(juce::jlimit(0.0f, 1.0f, shaped));
        }
        repaint();
    }

    void applyLogisticEaseCurve(float steepness)
    {
        recordUndoState();
        // Normierte logistische S-Kurve mit exakt erhaltenen Endpunkten.
        const float k = juce::jlimit(0.5f, 10.0f, steepness);
        const auto sigmoid = [k](float x)
        {
            return 1.0f / (1.0f + std::exp(-k * (x - 0.5f)));
        };
        const float low = sigmoid(0.0f);
        const float high = sigmoid(1.0f);
        const float range = juce::jmax(0.0001f, high - low);

        for (auto& point : points)
        {
            const float value = juce::jlimit(0.0f, 1.0f, point.load());
            const float shaped = (sigmoid(value) - low) / range;
            point.store(juce::jlimit(0.0f, 1.0f, shaped));
        }
        repaint();
    }

    void applyExponentialEaseOutCurve(float exponent)
    {
        recordUndoState();
        // Normiertes Ease-out: schneller Anstieg am Anfang, sanfte Annäherung an 100 %.
        const float safeExponent = juce::jlimit(1.1f, 6.0f, exponent);
        const float denominator = 1.0f - std::exp(-safeExponent);
        for (auto& point : points)
        {
            const float value = juce::jlimit(0.0f, 1.0f, point.load());
            const float shaped = (1.0f - std::exp(-safeExponent * value)) / denominator;
            point.store(juce::jlimit(0.0f, 1.0f, shaped));
        }
        repaint();
    }

    void applyQuinticSmootherstepCurve()
    {
        recordUndoState();
        // Quintisches Smootherstep: besonders weicher Verlauf mit flacher Steigung an beiden Enden.
        for (auto& point : points)
        {
            const float value = juce::jlimit(0.0f, 1.0f, point.load());
            const float value2 = value * value;
            const float value3 = value2 * value;
            const float shaped = value3 * (value * (value * 6.0f - 15.0f) + 10.0f);
            point.store(juce::jlimit(0.0f, 1.0f, shaped));
        }
        repaint();
    }

    void applyQuadraticEaseInCurve()
    {
        recordUndoState();
        // Quadratisches Ease-in: langsamer Start, danach zunehmend steiler Anstieg.
        for (auto& point : points)
        {
            const float value = juce::jlimit(0.0f, 1.0f, point.load());
            const float shaped = value * value;
            point.store(juce::jlimit(0.0f, 1.0f, shaped));
        }
        repaint();
    }

    void applyQuadraticEaseOutCurve()
    {
        recordUndoState();
        // Quadratisches Ease-out: schneller Start, danach zunehmend sanfter Abschluss.
        for (auto& point : points)
        {
            const float value = juce::jlimit(0.0f, 1.0f, point.load());
            const float remaining = 1.0f - value;
            const float shaped = 1.0f - remaining * remaining;
            point.store(juce::jlimit(0.0f, 1.0f, shaped));
        }
        repaint();
    }

    void applyCubicEaseInCurve()
    {
        recordUndoState();
        // Kubisches Ease-in: langsamer Start mit noch stärker ansteigendem Verlauf.
        for (auto& point : points)
        {
            const float value = juce::jlimit(0.0f, 1.0f, point.load());
            const float shaped = value * value * value;
            point.store(juce::jlimit(0.0f, 1.0f, shaped));
        }
        repaint();
    }

    void applyCubicEaseOutCurve()
    {
        recordUndoState();
        // Kubisches Ease-out: schneller Start und besonders sanfte Annäherung an 100 %.
        for (auto& point : points)
        {
            const float value = juce::jlimit(0.0f, 1.0f, point.load());
            const float remaining = 1.0f - value;
            const float shaped = 1.0f - remaining * remaining * remaining;
            point.store(juce::jlimit(0.0f, 1.0f, shaped));
        }
        repaint();
    }

    void mirrorCurveAroundAverage()
    {
        recordUndoState();
        // Spiegelt jede Abweichung am Durchschnitt auf die Gegenseite.
        float average = 0.0f;
        for (const auto& point : points)
            average += point.load();
        average /= 16.0f;

        for (auto& point : points)
        {
            const float mirrored = average - (point.load() - average);
            point.store(juce::jlimit(0.0f, 1.0f, mirrored));
        }
        repaint();
    }

    void applySmoothStepShape()
    {
        recordUndoState();
        // Formt jeden normierten Punkt mit Smoothstep und begrenzt ihn auf 0..1.
        for (auto& point : points)
        {
            const float value = juce::jlimit(0.0f, 1.0f, point.load());
            const float shaped = value * value * (3.0f - 2.0f * value);
            point.store(juce::jlimit(0.0f, 1.0f, shaped));
        }
        repaint();
    }

    void adjustCurveContrast(float factor)
    {
        recordUndoState();
        // Kontrast um den Mittelwert verändern, ohne den Wertebereich zu verlassen.
        const float safeFactor = juce::jlimit(0.0f, 4.0f, factor);
        float average = 0.0f;
        for (const auto& point : points)
            average += point.load();
        average /= 16.0f;

        for (auto& point : points)
        {
            const float adjusted = average + (point.load() - average) * safeFactor;
            point.store(juce::jlimit(0.0f, 1.0f, adjusted));
        }
        repaint();
    }

    void reverseCurve()
    {
        recordUndoState();
        std::array<float, 16> reversed {};
        for (int i = 0; i < 16; ++i)
            reversed[(size_t)i] = points[(size_t)(15 - i)].load();
        for (int i = 0; i < 16; ++i)
            points[(size_t)i].store(reversed[(size_t)i]);
        repaint();
    }

    void rotateCurve(int offset)
    {
        recordUndoState();
        std::array<float, 16> rotated {};
        const int shift = ((offset % 16) + 16) % 16;
        for (int i = 0; i < 16; ++i)
            rotated[(size_t)i] = points[(size_t)((i + shift) % 16)].load();
        for (int i = 0; i < 16; ++i)
            points[(size_t)i].store(rotated[(size_t)i]);
        repaint();
    }

    void copyCurveToClipboard()
    {
        for (int i = 0; i < 16; ++i)
            curveClipboard[(size_t)i] = points[(size_t)i].load();
        curveClipboardValid = true;
    }

    bool pasteCurveFromClipboard()
    {
        recordUndoState();
        if (!curveClipboardValid)
            return false;
        for (int i = 0; i < 16; ++i)
            points[(size_t)i].store(juce::jlimit(0.0f, 1.0f,
                curveClipboard[(size_t)i]));
        repaint();
        return true;
    }

    juce::Array<juce::var> getPointValues() const
    {
        juce::Array<juce::var> values;
        for (const auto& point : points)
            values.add(point.load());
        return values;
    }

    void setPointValues(const juce::Array<juce::var>& values)
    {
        if (values.size() != 16)
            return;
        for (int i = 0; i < 16; ++i)
            points[(size_t)i].store(juce::jlimit(0.0f, 1.0f,
                (float)(double)values.getReference(i)));
        repaint();
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xff171d27));
        g.setColour(juce::Colour(0xff79dca5));
        g.setFont(juce::Font(15.0f, juce::Font::bold));
        g.drawText("MASTER VOLUME AUTOMATION  |  16 STEPS", 8, 2, getWidth() - 16, 20,
                   juce::Justification::centredLeft);

        auto area = getLocalBounds().withTrimmedTop(24).reduced(8, 3);
        if (area.getWidth() < 2 || area.getHeight() < 2)
            return;
        g.setColour(juce::Colour(0xff303a49));
        for (int i = 0; i <= 16; ++i)
        {
            const int x = area.getX() + i * area.getWidth() / 16;
            g.drawVerticalLine(x, (float)area.getY(), (float)area.getBottom());
        }
        g.drawHorizontalLine(area.getY() + area.getHeight() / 2,
                             (float)area.getX(), (float)area.getRight());

        juce::Path curve;
        for (int i = 0; i < 16; ++i)
        {
            const float x = (float)area.getX() + (float)i * (float)area.getWidth() / 15.0f;
            const float y = (float)area.getBottom() - points[(size_t)i].load() * (float)area.getHeight();
            if (i == 0) curve.startNewSubPath(x, y);
            else curve.lineTo(x, y);
        }
        g.setColour(juce::Colour(0xff49c58a));
        g.strokePath(curve, juce::PathStrokeType(2.2f));
        for (int i = 0; i < 16; ++i)
        {
            const float x = (float)area.getX() + (float)i * (float)area.getWidth() / 15.0f;
            const float y = (float)area.getBottom() - points[(size_t)i].load() * (float)area.getHeight();
            g.fillEllipse(x - 3.5f, y - 3.5f, 7.0f, 7.0f);
        }
        g.setColour(juce::Colours::lightgrey);
        g.setFont(10.0f);
        g.drawText("100%", area.getX(), area.getY() - 1, 34, 12, juce::Justification::left);
        g.drawText("0%", area.getX(), area.getBottom() - 11, 24, 12, juce::Justification::left);
    }

    void mouseDown(const juce::MouseEvent& event) override
    {
        grabKeyboardFocus();
        recordUndoState();
        editPoint(event);
    }
    void mouseDrag(const juce::MouseEvent& event) override { editPoint(event); }

    void mouseDoubleClick(const juce::MouseEvent& event) override
    {
        if (!getLocalBounds().contains(event.getPosition()))
            return;
        grabKeyboardFocus();
        recordUndoState();
        for (auto& point : points)
            point.store(1.0f);
        repaint();
    }

private:
    void editPoint(const juce::MouseEvent& event)
    {
        auto area = getLocalBounds().withTrimmedTop(24).reduced(8, 3);
        if (area.getWidth() < 2 || area.getHeight() < 2 || !area.contains(event.getPosition()))
            return;
        const int index = juce::jlimit(0, 15,
            (int)std::round((double)(event.x - area.getX()) * 15.0 / (double)area.getWidth()));
        const float value = event.mods.isRightButtonDown() ? 1.0f
            : juce::jlimit(0.0f, 1.0f,
                1.0f - (float)(event.y - area.getY()) / (float)area.getHeight());
        points[(size_t)index].store(value);
        repaint();
    }

    using CurveSnapshot = std::array<float, 16>;

    CurveSnapshot captureSnapshot() const
    {
        CurveSnapshot snapshot {};
        for (int i = 0; i < 16; ++i)
            snapshot[(size_t)i] = points[(size_t)i].load();
        return snapshot;
    }

    void restoreSnapshot(const CurveSnapshot& snapshot)
    {
        for (int i = 0; i < 16; ++i)
            points[(size_t)i].store(juce::jlimit(0.0f, 1.0f, snapshot[(size_t)i]));
        repaint();
    }

    void recordUndoState()
    {
        const auto snapshot = captureSnapshot();
        if (!undoHistory.empty())
        {
            bool identical = true;
            for (int i = 0; i < 16; ++i)
                if (std::abs(undoHistory.back()[(size_t)i] - snapshot[(size_t)i]) > 0.000001f)
                { identical = false; break; }
            // Avoid adding duplicate states; the current state is already the latest undo point.
            if (identical) return;
        }
        undoHistory.push_back(snapshot);
        if (undoHistory.size() > 64) undoHistory.erase(undoHistory.begin());
        redoHistory.clear();
    }

    std::array<std::atomic<float>, 16> points {};
    std::vector<CurveSnapshot> undoHistory, redoHistory;
    std::atomic<bool> smoothInterpolation { false };
    inline static std::array<float, 16> curveClipboard {};
    inline static bool curveClipboardValid = false;
};


class PlaylistGridComponent : public juce::Component
{
public:
    static constexpr int trackCount = 8;
    static constexpr int barCount = 16;
    using ClipGrid = std::array<std::array<bool, barCount>, trackCount>;

    PlaylistGridComponent()
    {
        setWantsKeyboardFocus(false);
// //         setTooltip("Playlist: Clip-Zelle; M = Mute; S = Solo; G = Lane-Pegel; P = Programm; PAN = Panorama; TR = Transposition; CH = MIDI-Kanal (2–16, Klick zum Wechseln)");
    }

    const ClipGrid& getClips() const noexcept { return clips; }
    void setLaneStateChangedCallback(std::function<void()> callback)
    { laneStateChangedCallback = std::move(callback); }
    bool isLaneMuted(int track) const noexcept
    { return track >= 0 && track < trackCount ? laneMuted[(size_t)track] : false; }
    bool isLaneSolo(int track) const noexcept
    { return track >= 0 && track < trackCount ? laneSolo[(size_t)track] : false; }
    void setLaneStates(const std::array<bool, trackCount>& muted,
                       const std::array<bool, trackCount>& solo)
    {
        laneMuted = muted;
        laneSolo = solo;
        if (laneStateChangedCallback) laneStateChangedCallback();
        repaint();
    }
    const std::array<bool, trackCount>& getLaneMutedStates() const noexcept { return laneMuted; }
    const std::array<bool, trackCount>& getLaneSoloStates() const noexcept { return laneSolo; }
    const std::array<float, trackCount>& getLaneGains() const noexcept { return laneGain; }
    const std::array<int, trackCount>& getLanePrograms() const noexcept { return laneProgram; }
    const std::array<int, trackCount>& getLanePans() const noexcept { return lanePan; }
    const std::array<int, trackCount>& getLaneTransposes() const noexcept { return laneTranspose; }
    const std::array<int, trackCount>& getLaneMidiChannels() const noexcept { return laneMidiChannel; }
    void setLaneMidiChannels(const std::array<int, trackCount>& values)
    {
        // Jede Playlist-Lane bekommt einen eindeutigen MIDI-Kanal.
        // Ungueltige oder doppelte gespeicherte Werte werden deterministisch
        // auf den naechsten noch freien Kanal im Bereich 2 bis 16 gelegt.
        std::array<bool, 17> usedChannels {};
        for (int i = 0; i < trackCount; ++i)
        {
            const int requested = juce::jlimit(2, 16, values[(size_t)i]);
            int selected = requested;
            if (usedChannels[(size_t)selected])
            {
                selected = 2;
                while (selected <= 16 && usedChannels[(size_t)selected])
                    ++selected;
            }
            // Bei acht Lanes und 15 verfuegbaren Kanaelen ist immer Platz.
            selected = juce::jlimit(2, 16, selected);
            laneMidiChannel[(size_t)i] = selected;
            usedChannels[(size_t)selected] = true;
        }
        if (laneStateChangedCallback) laneStateChangedCallback();
        repaint();
    }
    void setLaneTransposes(const std::array<int, trackCount>& values)
    {
        for (int i = 0; i < trackCount; ++i) laneTranspose[(size_t)i] = juce::jlimit(-24, 24, values[(size_t)i]);
        if (laneStateChangedCallback) laneStateChangedCallback();
        repaint();
    }
    void setLanePans(const std::array<int, trackCount>& pans)
    {
        for (int i = 0; i < trackCount; ++i)
            lanePan[(size_t)i] = juce::jlimit(-100, 100, pans[(size_t)i]);
        if (laneStateChangedCallback) laneStateChangedCallback();
        repaint();
    }
    void setLanePrograms(const std::array<int, trackCount>& programs)
    {
        for (int i = 0; i < trackCount; ++i)
            laneProgram[(size_t)i] = juce::jlimit(0, 127, programs[(size_t)i]);
        repaint();
    }
    void setLaneGains(const std::array<float, trackCount>& gains)
    {
        for (int i = 0; i < trackCount; ++i)
            laneGain[(size_t)i] = juce::jlimit(0.0f, 1.0f, gains[(size_t)i]);
        repaint();
    }
    void setClips(const ClipGrid& value)
    {
        clips = value;
        undoHistory.clear();
        redoHistory.clear();
        repaint();
    }

    bool hasUndo() const noexcept { return !undoHistory.empty(); }
    bool hasRedo() const noexcept { return !redoHistory.empty(); }

    bool undo()
    {
        if (undoHistory.empty()) return false;
        redoHistory.push_back(captureSnapshot());
        restoreSnapshot(undoHistory.back());
        undoHistory.pop_back();
        if (laneStateChangedCallback) laneStateChangedCallback();
        repaint();
        return true;
    }

    bool redo()
    {
        if (redoHistory.empty()) return false;
        undoHistory.push_back(captureSnapshot());
        if (undoHistory.size() > 128) undoHistory.erase(undoHistory.begin());
        restoreSnapshot(redoHistory.back());
        redoHistory.pop_back();
        if (laneStateChangedCallback) laneStateChangedCallback();
        repaint();
        return true;
    }

    void setPlaybackPosition(int bar, int track, bool active)
    {
        const int safeBar = active ? juce::jlimit(0, barCount - 1, bar) : -1;
        const int safeTrack = active ? juce::jlimit(0, trackCount - 1, track) : -1;
        if (playbackBar != safeBar || playbackTrack != safeTrack)
        {
            playbackBar = safeBar;
            playbackTrack = safeTrack;
            repaint();
        }
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xff171c23));
        auto bounds = getLocalBounds().reduced(8);
        auto header = bounds.removeFromTop(24);
        g.setColour(juce::Colour(0xff79dca5));
        g.setFont(juce::Font(15.0f, juce::Font::bold));
        g.drawText(playbackBar >= 0
            ? "PLAYLIST  |  TAKT " + juce::String(playbackBar + 1)
                + "  |  SLOT " + juce::String(playbackTrack + 1)
            : "PLAYLIST  |  16 TAKTE  |  BEREIT", header,
            juce::Justification::centredLeft);
        const int labelW = 330;
        const int rowH = juce::jmax(12, bounds.getHeight() / trackCount);
        const int cellW = juce::jmax(8, (bounds.getWidth() - labelW) / barCount);
        for (int track = 0; track < trackCount; ++track)
        {
            auto row = juce::Rectangle<int>(bounds.getX(), bounds.getY() + track * rowH,
                                             bounds.getWidth(), rowH - 2);
            g.setColour(juce::Colour(0xff202833));
            g.fillRoundedRectangle(row.toFloat(), 3.0f);
            g.setColour(juce::Colour(0xffc4ccd5));
            g.setFont(juce::Font(11.0f));
            auto controls = row.removeFromLeft(labelW);
            g.drawText("SLOT " + juce::String(track + 1), controls.removeFromLeft(45).reduced(2, 0),
                       juce::Justification::centredLeft);
            auto muteCell = controls.removeFromLeft(23).reduced(1, 2);
            g.setColour(laneMuted[(size_t)track] ? juce::Colour(0xffd66b6b) : juce::Colour(0xff394653));
            g.fillRoundedRectangle(muteCell.toFloat(), 3.0f);
            g.setColour(juce::Colour(0xfff4f7fb));
            g.drawText("M", muteCell, juce::Justification::centred);
            auto soloCell = controls.removeFromLeft(23).reduced(1, 2);
            g.setColour(laneSolo[(size_t)track] ? juce::Colour(0xffd9ad55) : juce::Colour(0xff394653));
            g.fillRoundedRectangle(soloCell.toFloat(), 3.0f);
            g.setColour(juce::Colour(0xfff4f7fb));
            g.drawText("S", soloCell, juce::Justification::centred);
            auto gainCell = controls.removeFromLeft(72).reduced(1, 2);
            g.setColour(juce::Colour(0xff263a33));
            g.fillRoundedRectangle(gainCell.toFloat(), 3.0f);
            auto gainFill = gainCell.withWidth(juce::roundToInt(
                gainCell.getWidth() * laneGain[(size_t)track]));
            g.setColour(juce::Colour(0xff397d5c));
            g.fillRoundedRectangle(gainFill.toFloat(), 3.0f);
            g.setColour(juce::Colour(0xffe1f8eb));
            g.drawText(juce::String(juce::roundToInt(laneGain[(size_t)track] * 100.0f)) + "%",
                       gainCell, juce::Justification::centred);
            auto programCell = controls.removeFromLeft(34).reduced(1, 2);
            g.setColour(juce::Colour(0xff263342));
            g.fillRoundedRectangle(programCell.toFloat(), 3.0f);
            g.setColour(juce::Colour(0xffd8e6f2));
            g.drawText("P" + juce::String(laneProgram[(size_t)track] + 1), programCell,
                       juce::Justification::centred);
            auto panCell = controls.removeFromLeft(48).reduced(1, 2);
            g.setColour(juce::Colour(0xff263a33));
            g.fillRoundedRectangle(panCell.toFloat(), 3.0f);
            g.setColour(juce::Colour(0xffe1f8eb));
            const int pan = lanePan[(size_t)track];
            g.drawText(pan == 0 ? "PAN C" : "PAN " + juce::String(pan > 0 ? "+" : "") + juce::String(pan),
                       panCell, juce::Justification::centred);
            auto transposeCell = controls.removeFromLeft(38).reduced(1, 2);
            g.setColour(juce::Colour(0xff263342));
            g.fillRoundedRectangle(transposeCell.toFloat(), 3.0f);
            g.setColour(juce::Colour(0xffd8e6f2));
            const int transpose = laneTranspose[(size_t)track];
            g.drawText(transpose == 0 ? "TR 0" : "TR " + juce::String(transpose > 0 ? "+" : "") + juce::String(transpose),
                       transposeCell, juce::Justification::centred);
            auto midiChannelCell = controls.removeFromLeft(30).reduced(1, 2);
            g.setColour(juce::Colour(0xff263a33));
            g.fillRoundedRectangle(midiChannelCell.toFloat(), 3.0f);
            g.setColour(juce::Colour(0xffe1f8eb));
            g.drawText("CH " + juce::String(laneMidiChannel[(size_t)track]),
                       midiChannelCell, juce::Justification::centred);
            for (int bar = 0; bar < barCount; ++bar)
            {
                auto cell = juce::Rectangle<int>(bounds.getX() + labelW + bar * cellW,
                    bounds.getY() + track * rowH + 2, cellW - 2, rowH - 6);
                g.setColour(clips[(size_t)track][(size_t)bar]
                    ? juce::Colour(0xff48b982) : juce::Colour(0xff303b48));
                g.fillRoundedRectangle(cell.toFloat(), 2.5f);
                if (bar % 4 == 0)
                {
                    g.setColour(juce::Colour(0x5579dca5));
                    g.drawRect(cell, 1);
                }
                if (playbackBar == bar && playbackTrack == track)
                {
                    g.setColour(juce::Colour(0xfff4f7fb));
                    g.drawRoundedRectangle(cell.toFloat().reduced(1.0f), 2.5f, 2.0f);
                }
            }
            if (playbackTrack == track)
            {
                g.setColour(juce::Colour(0xfff4f7fb));
                g.drawRoundedRectangle(row.toFloat().reduced(1.0f), 3.0f, 1.5f);
            }
        }
        if (playbackBar >= 0)
        {
            const int playheadX = bounds.getX() + labelW + playbackBar * cellW;
            g.setColour(juce::Colour(0xfff4f7fb));
            g.drawLine((float)playheadX, (float)bounds.getY(), (float)playheadX,
                       (float)(bounds.getY() + rowH * trackCount - 2), 1.5f);
        }
    }

    void mouseDown(const juce::MouseEvent& event) override
    {
        auto bounds = getLocalBounds().reduced(8);
        bounds.removeFromTop(24);
        const int labelW = 330;
        const int rowH = juce::jmax(12, bounds.getHeight() / trackCount);
        const int cellW = juce::jmax(8, (bounds.getWidth() - labelW) / barCount);
        const int localX = event.x - bounds.getX();
        const int y = event.y - bounds.getY();
        if (localX < 0 || y < 0) return;
        const int track = y / rowH;
        if (track < 0 || track >= trackCount) return;
        if (localX < labelW)
        {
            const int controlX = localX - 45;
            if (controlX < 0 || controlX >= 268) return;
            if (controlX < 23 || (controlX >= 23 && controlX < 46))
            {
                undoHistory.push_back(captureSnapshot());
                if (undoHistory.size() > 128) undoHistory.erase(undoHistory.begin());
                redoHistory.clear();
                if (controlX < 23)
                    laneMuted[(size_t)track] = !laneMuted[(size_t)track];
                else
                    laneSolo[(size_t)track] = !laneSolo[(size_t)track];
                if (laneStateChangedCallback) laneStateChangedCallback();
            }
            else if (controlX < 118)
            {
                undoHistory.push_back(captureSnapshot());
                if (undoHistory.size() > 128) undoHistory.erase(undoHistory.begin());
                redoHistory.clear();
                draggingGainTrack = track;
                updateGainFromMouseX(localX);
            }
            else if (controlX < 152)
            {
                undoHistory.push_back(captureSnapshot());
                if (undoHistory.size() > 128) undoHistory.erase(undoHistory.begin());
                redoHistory.clear();
                laneProgram[(size_t)track] = (laneProgram[(size_t)track] + 1) % 128;
                if (laneStateChangedCallback) laneStateChangedCallback();
            }
            else if (controlX < 200)
            {
                undoHistory.push_back(captureSnapshot());
                if (undoHistory.size() > 128) undoHistory.erase(undoHistory.begin());
                redoHistory.clear();
                static constexpr int panSteps[] { -100, -50, 0, 50, 100 };
                int next = 0;
                for (int i = 0; i < 5; ++i)
                    if (panSteps[i] == lanePan[(size_t)track]) next = (i + 1) % 5;
                lanePan[(size_t)track] = panSteps[next];
                if (laneStateChangedCallback) laneStateChangedCallback();
            }
            else if (controlX < 238)
            {
                undoHistory.push_back(captureSnapshot());
                if (undoHistory.size() > 128) undoHistory.erase(undoHistory.begin());
                redoHistory.clear();
                static constexpr int transposeSteps[] { 0, 12, -12, 24, -24 };
                int next = 0;
                for (int i = 0; i < 5; ++i)
                    if (transposeSteps[i] == laneTranspose[(size_t)track]) next = (i + 1) % 5;
                laneTranspose[(size_t)track] = transposeSteps[next];
                if (laneStateChangedCallback) laneStateChangedCallback();
            }
            else
            {
                undoHistory.push_back(captureSnapshot());
                if (undoHistory.size() > 128) undoHistory.erase(undoHistory.begin());
                redoHistory.clear();
                const int previousChannel = laneMidiChannel[(size_t)track];
                const int nextChannel = previousChannel >= 16 ? 2 : previousChannel + 1;
                // Beim Kanalwechsel tauschen zwei Lanes ihre Kanaele, statt
                // versehentlich denselben Kanal zu teilen. So bleibt das
                // MIDI-Routing auch bei manuellen Aenderungen eindeutig.
                for (int other = 0; other < trackCount; ++other)
                {
                    if (other != track
                        && laneMidiChannel[(size_t)other] == nextChannel)
                    {
                        laneMidiChannel[(size_t)other] = previousChannel;
                        break;
                    }
                }
                laneMidiChannel[(size_t)track] = nextChannel;
                if (laneStateChangedCallback) laneStateChangedCallback();
            }
            repaint();
            return;
        }
        const int bar = (localX - labelW) / cellW;
        if (bar < 0 || bar >= barCount) return;
        undoHistory.push_back(captureSnapshot());
        if (undoHistory.size() > 128) undoHistory.erase(undoHistory.begin());
        redoHistory.clear();
        clips[(size_t)track][(size_t)bar] = !clips[(size_t)track][(size_t)bar];
        repaint();
    }

    void mouseDrag(const juce::MouseEvent& event) override
    {
        if (draggingGainTrack < 0 || draggingGainTrack >= trackCount)
            return;
        auto bounds = getLocalBounds().reduced(8);
        bounds.removeFromTop(24);
        updateGainFromMouseX(event.x - bounds.getX());
        repaint();
    }

    void mouseUp(const juce::MouseEvent&) override
    {
        draggingGainTrack = -1;
    }

private:
    void updateGainFromMouseX(int localX)
    {
        // Label controls begin after the 45 px slot name and two 23 px buttons.
        constexpr int gainStart = 45 + 23 + 23;
        constexpr int gainWidth = 72;
        laneGain[(size_t)draggingGainTrack] = juce::jlimit(0.0f, 1.0f,
            (float)(localX - gainStart) / (float)gainWidth);
    }

    struct EditSnapshot
    {
        ClipGrid clips {};
        std::array<bool, trackCount> muted {};
        std::array<bool, trackCount> solo {};
        std::array<float, trackCount> gains {};
        std::array<int, trackCount> programs {};
        std::array<int, trackCount> pans {};
        std::array<int, trackCount> transposes {};
        std::array<int, trackCount> midiChannels {};
    };
    EditSnapshot captureSnapshot() const
    { return { clips, laneMuted, laneSolo, laneGain, laneProgram, lanePan, laneTranspose, laneMidiChannel }; }
    void restoreSnapshot(const EditSnapshot& snapshot)
    {
        clips = snapshot.clips;
        laneMuted = snapshot.muted;
        laneSolo = snapshot.solo;
        laneGain = snapshot.gains;
        laneProgram = snapshot.programs;
        lanePan = snapshot.pans;
        laneTranspose = snapshot.transposes;
        laneMidiChannel = snapshot.midiChannels;
        if (laneStateChangedCallback) laneStateChangedCallback();
    }
    ClipGrid clips {};
    std::array<bool, trackCount> laneMuted {};
    std::array<bool, trackCount> laneSolo {};
    std::array<float, trackCount> laneGain { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
    std::array<int, trackCount> laneProgram {};
    std::array<int, trackCount> lanePan {};
    std::array<int, trackCount> laneTranspose {};
    std::array<int, trackCount> laneMidiChannel { 2, 3, 4, 5, 6, 7, 8, 9 };
    std::vector<EditSnapshot> undoHistory, redoHistory;
    std::function<void()> laneStateChangedCallback;
    int playbackBar = -1;
    int playbackTrack = -1;
    int draggingGainTrack = -1;
};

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

class MintStudio : public juce::AudioAppComponent, private juce::Timer
{
public:
    MintStudio()
        : keyboard(midiState,
                   juce::MidiKeyboardComponent::horizontalKeyboard)
    {
        setLookAndFeel(&lookAndFeel);
        for (auto& samplePointer : samplePointers)
            samplePointer.store(nullptr);
        for (int slot = 0; slot < 8; ++slot)
        {
            arrangerSlotStored[(size_t)slot].store(false);
            arrangerBpms[(size_t)slot].store(140.0);
            arrangerSwings[(size_t)slot].store(0.0f);
            for (int row = 0; row < 4; ++row)
                for (int step = 0; step < 16; ++step)
                    arrangerPatterns[(size_t)slot][(size_t)row][(size_t)step].store(false);
        }

        title.setText("MintStudio", juce::dontSendNotification);
        title.setFont(juce::Font(30.0f, juce::Font::bold));
        title.setColour(juce::Label::textColourId,
                        juce::Colour(0xff79dca5));
        addAndMakeVisible(title);

        info.setText("DIGITAL AUDIO WORKSTATION | VERSION 2.67",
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
            arrangerEnabled.store(false);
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
            arrangerEnabled.store(false);
            status.setText("Sequencer gestoppt",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(stopButton);

        metronomeButton.setButtonText("CLICK: OFF");
        metronomeButton.setClickingTogglesState(true);
        metronomeButton.setTooltip("Metronom auf jedem Viertelschlag einschalten; wird bei WAV- und Song-Export mitgerendert");
        metronomeButton.onClick = [this]
        {
            const bool enabled = metronomeButton.getToggleState();
            metronomeEnabled.store(enabled);
            metronomeButton.setButtonText(enabled ? "CLICK: ON" : "CLICK: OFF");
        };
        addAndMakeVisible(metronomeButton);

        metronomeLevelLabel.setText("CLICK LEVEL", juce::dontSendNotification);
        metronomeLevelLabel.setColour(juce::Label::textColourId, juce::Colours::white);
        addAndMakeVisible(metronomeLevelLabel);
        metronomeLevelSlider.setSliderStyle(juce::Slider::LinearHorizontal);
        metronomeLevelSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 42, 22);
        metronomeLevelSlider.setRange(0.0, 1.0, 0.01);
        metronomeLevelSlider.setValue(0.65, juce::dontSendNotification);
        metronomeLevelSlider.setTooltip("Lautstärke des Metronoms bei Wiedergabe und Export");
        metronomeLevelSlider.onValueChange = [this]
        {
            metronomeLevel.store((float)metronomeLevelSlider.getValue());
        };
        addAndMakeVisible(metronomeLevelSlider);

        tapTempoButton.setButtonText("TAP TEMPO");
        tapTempoButton.setTooltip("Viermal im gewünschten Tempo tippen, um BPM automatisch zu setzen; Ctrl+Shift+Alt+T simuliert einen Tap");
        tapTempoButton.onClick = [this]
        {
            const double now = juce::Time::getMillisecondCounterHiRes();
            if (lastTempoTapMs > 0.0)
            {
                const double interval = now - lastTempoTapMs;
                if (interval >= 200.0 && interval <= 2000.0)
                {
                    tempoTapIntervals[(size_t)tempoTapWrite] = interval;
                    tempoTapWrite = (tempoTapWrite + 1) % (int)tempoTapIntervals.size();
                    tempoTapCount = juce::jmin(tempoTapCount + 1,
                                               (int)tempoTapIntervals.size());
                    double total = 0.0;
                    for (int i = 0; i < tempoTapCount; ++i)
                        total += tempoTapIntervals[(size_t)i];
                    const double detectedBpm = juce::jlimit(
                        60.0, 200.0, 60000.0 / (total / (double)tempoTapCount));
                    bpm.store(detectedBpm);
                    bpmSlider.setValue(detectedBpm, juce::dontSendNotification);
                    status.setText("Tap Tempo: " + juce::String(detectedBpm, 1) + " BPM",
                                   juce::dontSendNotification);
                }
                else
                {
                    tempoTapCount = 0;
                    tempoTapWrite = 0;
                }
            }
            lastTempoTapMs = now;
        };
        addAndMakeVisible(tapTempoButton);

        bpmLabel.setText("BPM", juce::dontSendNotification);
        bpmLabel.setColour(juce::Label::textColourId,
                           juce::Colours::white);
        addAndMakeVisible(bpmLabel);

        bpmSlider.setRange(60.0, 200.0, 1.0);
        bpmSlider.setTooltip("Tempo in BPM; Ctrl+Shift+Alt+Up/Down: 1 BPM, PageUp/PageDown: 5 BPM, 0: Reset auf 140 BPM");
        bpmSlider.setValue(140.0);
        bpmSlider.setTextBoxStyle(
            juce::Slider::TextBoxRight, false, 65, 28);
        bpmSlider.onValueChange = [this]
        {
            bpm.store(bpmSlider.getValue());
        };
        addAndMakeVisible(bpmSlider);

        loadButton.setButtonText("VST3 INSTRUMENT");
        loadButton.setTooltip("Instrument laden oder das aktuelle VST3-Instrument entladen");
        loadButton.onClick = [this]
        {
            bool hasLoadedInstrument = false;
            bool hasPluginEditor = false;
            {
                const juce::ScopedLock lock(pluginLock);
                hasLoadedInstrument = (plugin != nullptr);
                hasPluginEditor = (pluginWindow != nullptr);
            }

            juce::PopupMenu menu;
            menu.addItem(1, "VST3-Instrument laden …");
            menu.addItem(2, "Plugin-Editor anzeigen", hasPluginEditor);
            menu.addItem(3, "Aktuelles Instrument entladen", hasLoadedInstrument);
            menu.showMenuAsync(juce::PopupMenu::Options(), [this](int result)
            {
                if (result == 1)
                    loadPlugin();
                else if (result == 2)
                    showPluginEditor();
                else if (result == 3)
                    unloadPlugin();
            });
        };
        addAndMakeVisible(loadButton);

        swingLabel.setText("SWING", juce::dontSendNotification);
        swingLabel.setColour(juce::Label::textColourId, juce::Colours::white);
        addAndMakeVisible(swingLabel);

        swingSlider.setRange(0.0, 0.45, 0.01);
        swingSlider.setValue(0.0);
        swingSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 48, 24);
        swingSlider.onValueChange = [this]
        {
            swing.store((float)swingSlider.getValue());
        };
        swingSlider.setTooltip("Swing-Anteil für gerade/ungerade 16tel");
        addAndMakeVisible(swingSlider);

        const juce::String envelopeNames[] { "A", "D", "S", "R" };
        for (int i = 0; i < 4; ++i)
        {
            envelopeLabels[i].setText(envelopeNames[i], juce::dontSendNotification);
            envelopeLabels[i].setColour(juce::Label::textColourId, juce::Colours::white);
            envelopeLabels[i].setTooltip(i == 0 ? "Attack" : i == 1 ? "Decay" : i == 2 ? "Sustain" : "Release");
            addAndMakeVisible(envelopeLabels[i]);
            envelopeSliders[i].setSliderStyle(juce::Slider::LinearHorizontal);
            envelopeSliders[i].setTextBoxStyle(juce::Slider::TextBoxRight, false, 34, 20);
            envelopeSliders[i].setRange(i == 2 ? 0.0 : 0.001, i == 2 ? 1.0 : 2.0, 0.001);
            envelopeSliders[i].setValue(i == 0 ? 0.002 : i == 1 ? 0.08 : i == 2 ? 0.85 : 0.12,
                                        juce::dontSendNotification);
            envelopeSliders[i].onValueChange = [this, i]
            {
                envelopeValues[(size_t)i].store((float)envelopeSliders[i].getValue());
            };
            addAndMakeVisible(envelopeSliders[i]);
        }

        savePatternButton.setButtonText("PATTERN SAVE");
        savePatternButton.onClick = [this] { savePattern(); };
        addAndMakeVisible(savePatternButton);

        loadPatternButton.setButtonText("PATTERN LOAD");
        loadPatternButton.onClick = [this] { loadPattern(); };
        addAndMakeVisible(loadPatternButton);

        clearPatternButton.setButtonText("CLEAR ALL");
        clearPatternButton.setTooltip("Alle 64 Steps des aktuellen Patterns ausschalten; Ctrl+Shift+Alt+C");
        clearPatternButton.onClick = [this]
        {
            for (int row = 0; row < 4; ++row)
                for (int col = 0; col < 16; ++col)
                {
                    steps[row][col].store(false);
                    if (stepButtons[row][col] != nullptr)
                        stepButtons[row][col]->setToggleState(false, juce::dontSendNotification);
                }
            commitPatternHistory();
            status.setText("Pattern geleert", juce::dontSendNotification);
        };
        addAndMakeVisible(clearPatternButton);

        grooveButton.setButtonText("BASIC GROOVE");
        grooveButton.setTooltip("Lädt einen einfachen 16-Step-Drum-Groove; Ctrl+Shift+Alt+G");
        grooveButton.onClick = [this]
        {
            const bool pattern[4][16] = {
                { true, false, false, false, true, false, false, false,
                  true, false, false, false, true, false, false, false },
                { false, false, false, false, true, false, false, false,
                  false, false, false, false, true, false, false, false },
                { true, false, true, false, true, false, true, false,
                  true, false, true, false, true, false, true, false },
                { false, false, false, false, true, false, false, false,
                  false, false, false, false, true, false, false, false }
            };
            for (int row = 0; row < 4; ++row)
                for (int col = 0; col < 16; ++col)
                {
                    steps[row][col].store(pattern[row][col]);
                    if (stepButtons[row][col] != nullptr)
                        stepButtons[row][col]->setToggleState(pattern[row][col], juce::dontSendNotification);
                }
            commitPatternHistory();
            status.setText("Basic Groove geladen", juce::dontSendNotification);
        };
        addAndMakeVisible(grooveButton);

        invertPatternButton.setButtonText("INVERT");
        invertPatternButton.setTooltip("Alle Steps des aktuellen Patterns umkehren; Ctrl+Shift+Alt+I");
        invertPatternButton.onClick = [this]
        {
            for (int row = 0; row < 4; ++row)
                for (int col = 0; col < 16; ++col)
                {
                    const bool inverted = ! steps[row][col].load();
                    steps[row][col].store(inverted);
                    if (stepButtons[row][col] != nullptr)
                        stepButtons[row][col]->setToggleState(inverted, juce::dontSendNotification);
                }
            commitPatternHistory();
            status.setText("Pattern umgekehrt", juce::dontSendNotification);
        };
        addAndMakeVisible(invertPatternButton);

        copyPatternButton.setButtonText("COPY");
        copyPatternButton.setTooltip("Aktuelles 4x16-Pattern kopieren; Ctrl+Shift+Alt+X");
        copyPatternButton.onClick = [this]
        {
            for (int row = 0; row < 4; ++row)
                for (int col = 0; col < 16; ++col)
                {
                    patternClipboard[(size_t)row][(size_t)col] =
                        steps[row][col].load();
                    patternVelocityClipboard[(size_t)row][(size_t)col] =
                        stepVelocities[(size_t)row][(size_t)col].load();
                }
            patternClipboardValid = true;
            status.setText("Pattern kopiert", juce::dontSendNotification);
        };
        addAndMakeVisible(copyPatternButton);

        pastePatternButton.setButtonText("PASTE");
        pastePatternButton.setTooltip("Kopiertes Pattern einsetzen; Ctrl+Shift+Alt+V");
        pastePatternButton.onClick = [this]
        {
            if (!patternClipboardValid)
            {
                status.setText("Zwischenablage ist leer – zuerst COPY drücken",
                               juce::dontSendNotification);
                return;
            }
            for (int row = 0; row < 4; ++row)
                for (int col = 0; col < 16; ++col)
                {
                    const bool active = patternClipboard[(size_t)row][(size_t)col];
                    steps[row][col].store(active);
                    stepVelocities[(size_t)row][(size_t)col].store(
                        patternVelocityClipboard[(size_t)row][(size_t)col]);
                    if (stepButtons[row][col] != nullptr)
                        stepButtons[row][col]->setToggleState(active,
                                                              juce::dontSendNotification);
                }
            commitPatternHistory();
            status.setText("Pattern eingefügt", juce::dontSendNotification);
        };
        addAndMakeVisible(pastePatternButton);

        shiftLeftButton.setButtonText("SHIFT <");
        shiftLeftButton.setTooltip("Alle Drum-Spuren um einen 16tel-Schritt nach links verschieben; Ctrl+Shift+Alt+J");
        shiftLeftButton.onClick = [this]
        {
            shiftPattern(-1);
            commitPatternHistory();
            status.setText("Pattern um einen Step nach links verschoben",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(shiftLeftButton);

        shiftRightButton.setButtonText("SHIFT >");
        shiftRightButton.setTooltip("Alle Drum-Spuren um einen 16tel-Schritt nach rechts verschieben; Ctrl+Shift+Alt+N");
        shiftRightButton.onClick = [this]
        {
            shiftPattern(1);
            commitPatternHistory();
            status.setText("Pattern um einen Step nach rechts verschoben",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(shiftRightButton);

        reversePatternButton.setButtonText("REVERSE");
        reversePatternButton.setTooltip("Jede Drum-Spur zeitlich umdrehen: Step 1 wird Step 16 usw.");
        reversePatternButton.onClick = [this]
        {
            for (int row = 0; row < 4; ++row)
            {
                std::array<bool, 16> reversed {};
                std::array<float, 16> reversedVelocities {};
                for (int col = 0; col < 16; ++col)
                {
                    reversed[(size_t)col] = steps[row][15 - col].load();
                    reversedVelocities[(size_t)col] =
                        stepVelocities[(size_t)row][(size_t)(15 - col)].load();
                }

                for (int col = 0; col < 16; ++col)
                {
                    const bool active = reversed[(size_t)col];
                    steps[row][col].store(active);
                    stepVelocities[(size_t)row][(size_t)col].store(
                        reversedVelocities[(size_t)col]);
                    if (stepButtons[row][col] != nullptr)
                        stepButtons[row][col]->setToggleState(active,
                                                              juce::dontSendNotification);
                }
            }
            commitPatternHistory();
            status.setText("Pattern zeitlich umgedreht", juce::dontSendNotification);
        };
        addAndMakeVisible(reversePatternButton);

        undoPatternButton.setButtonText("UNDO");
        undoPatternButton.setTooltip("Letzte Pattern-Änderung rückgängig machen; Ctrl+Shift+Alt+Z");
        undoPatternButton.onClick = [this] { undoPattern(); };
        addAndMakeVisible(undoPatternButton);

        redoPatternButton.setButtonText("REDO");
        redoPatternButton.setTooltip("Rückgängig gemachte Pattern-Änderung wiederholen; Ctrl+Shift+Alt+Y");
        redoPatternButton.onClick = [this] { redoPattern(); };
        addAndMakeVisible(redoPatternButton);

        patternBankSelect.addItem("BANK 1", 1);
        patternBankSelect.addItem("BANK 2", 2);
        patternBankSelect.addItem("BANK 3", 3);
        patternBankSelect.addItem("BANK 4", 4);
        patternBankSelect.addItem("BANK 5", 5);
        patternBankSelect.addItem("BANK 6", 6);
        patternBankSelect.addItem("BANK 7", 7);
        patternBankSelect.addItem("BANK 8", 8);
        patternBankSelect.setSelectedId(1, juce::dontSendNotification);
        patternBankSelect.setTooltip("Einen von acht internen Pattern-Speicherplätzen auswählen; Ctrl+Shift+Alt+1..8");
        addAndMakeVisible(patternBankSelect);

        storePatternBankButton.setButtonText("STORE BANK");
        storePatternBankButton.setTooltip("Aktuelles Pattern im ausgewählten Bank-Slot speichern; Ctrl+Shift+Alt+9");
        storePatternBankButton.onClick = [this]
        {
            const int bank = patternBankSelect.getSelectedId() - 1;
            if (bank < 0 || bank >= (int)patternBanks.size()) return;
            patternBanks[(size_t)bank] = capturePatternSnapshot();
            patternBankValid[(size_t)bank] = true;
            status.setText("Pattern in BANK " + juce::String(bank + 1) + " gespeichert",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(storePatternBankButton);

        recallPatternBankButton.setButtonText("RECALL BANK");
        recallPatternBankButton.setTooltip("Pattern aus dem ausgewählten Bank-Slot laden; Ctrl+Shift+Alt+L");
        recallPatternBankButton.onClick = [this]
        {
            const int bank = patternBankSelect.getSelectedId() - 1;
            if (bank < 0 || bank >= (int)patternBanks.size()) return;
            if (!patternBankValid[(size_t)bank])
            {
                status.setText("BANK " + juce::String(bank + 1) + " ist noch leer",
                               juce::dontSendNotification);
                return;
            }
            restorePatternSnapshot(patternBanks[(size_t)bank]);
            commitPatternHistory();
            status.setText("Pattern aus BANK " + juce::String(bank + 1) + " geladen",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(recallPatternBankButton);

        savePatternBanksButton.setButtonText("SAVE BANKS");
        savePatternBanksButton.setTooltip("Alle acht Pattern-Bänke inklusive Velocity dauerhaft in einer Datei speichern");
        savePatternBanksButton.onClick = [this] { savePatternBanks(); };
        addAndMakeVisible(savePatternBanksButton);

        loadPatternBanksButton.setButtonText("LOAD BANKS");
        loadPatternBanksButton.setTooltip("Acht Pattern-Bänke aus einer MintStudio-Bankdatei laden");
        loadPatternBanksButton.onClick = [this] { loadPatternBanks(); };
        addAndMakeVisible(loadPatternBanksButton);

        swingPresetSelect.addItem("SWING 0%", 1);
        swingPresetSelect.addItem("SWING 10%", 2);
        swingPresetSelect.addItem("SWING 20%", 3);
        swingPresetSelect.addItem("SWING 30%", 4);
        swingPresetSelect.addItem("SWING 40%", 5);
        swingPresetSelect.setSelectedId(1, juce::dontSendNotification);
        swingPresetSelect.setTooltip("Swing-Preset auf alle vier Drum-Spuren anwenden");
        swingPresetSelect.onChange = [this]
        {
            const int preset = swingPresetSelect.getSelectedId();
            if (preset < 1 || preset > 5) return;
            const float value = 0.10f * (float)(preset - 1);
            for (int row = 0; row < 4; ++row)
            {
                trackSwing[(size_t)row].store(value);
                trackSwingSliders[(size_t)row].setValue(value, juce::dontSendNotification);
            }
            commitPatternHistory();
            status.setText("Swing-Preset auf alle Spuren angewendet", juce::dontSendNotification);
        };
        addAndMakeVisible(swingPresetSelect);

        accentPatternButton.setButtonText("ACCENT GROOVE");
        accentPatternButton.setTooltip("Betont Steps auf den Viertelschlägen und setzt übrige aktive Steps etwas leiser; Ctrl+Shift+Alt+A");
        accentPatternButton.onClick = [this]
        {
            for (int row = 0; row < 4; ++row)
                for (int col = 0; col < 16; ++col)
                    if (steps[row][col].load())
                        stepVelocities[(size_t)row][(size_t)col].store(
                            (col % 4 == 0) ? 0.95f : 0.72f);
            commitPatternHistory();
            status.setText("Accent-Groove auf aktive Steps angewendet",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(accentPatternButton);

        humanizeVelocityButton.setButtonText("HUMANIZE VEL");
        humanizeVelocityButton.setTooltip("Zufällige, leichte Velocity-Abweichungen auf aktive Steps anwenden; Ctrl+Shift+Alt+U");
        humanizeVelocityButton.onClick = [this]
        {
            juce::Random random;
            int changed = 0;
            for (int row = 0; row < 4; ++row)
            {
                for (int col = 0; col < 16; ++col)
                {
                    if (!steps[row][col].load())
                        continue;
                    const float current = stepVelocities[(size_t)row][(size_t)col].load();
                    const float variation = (random.nextFloat() - 0.5f) * 0.16f;
                    const float adjusted = juce::jlimit(1.0f / 127.0f, 1.0f,
                                                        current + variation);
                    stepVelocities[(size_t)row][(size_t)col].store(adjusted);
                    ++changed;
                }
            }
            commitPatternHistory();
            velocitySlider.setValue(
                stepVelocities[(size_t)selectedVelocityRow][(size_t)selectedVelocityStep].load() * 127.0f,
                juce::dontSendNotification);
            updateVelocityLabel();
            status.setText("Velocity humanisiert: " + juce::String(changed) + " aktive Steps",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(humanizeVelocityButton);

        resetVelocityButton.setButtonText("RESET VEL");
        resetVelocityButton.setTooltip("Velocity aller aktiven Steps auf 100 von 127 zurücksetzen; Ctrl+Shift+Alt+W");
        resetVelocityButton.onClick = [this]
        {
            int changed = 0;
            for (int row = 0; row < 4; ++row)
            {
                for (int col = 0; col < 16; ++col)
                {
                    if (!steps[row][col].load())
                        continue;
                    stepVelocities[(size_t)row][(size_t)col].store(100.0f / 127.0f);
                    ++changed;
                }
            }
            commitPatternHistory();
            velocitySlider.setValue(
                stepVelocities[(size_t)selectedVelocityRow][(size_t)selectedVelocityStep].load() * 127.0f,
                juce::dontSendNotification);
            updateVelocityLabel();
            status.setText("Velocity zurückgesetzt: " + juce::String(changed) + " aktive Steps",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(resetVelocityButton);

        snareFillButton.setButtonText("SNARE FILL");
        snareFillButton.setTooltip("Ergänzt einen Snare-Fill auf den Steps 12, 14 und 16; Ctrl+Shift+Alt+F");
        snareFillButton.onClick = [this]
        {
            constexpr int fillSteps[] { 11, 13, 15 };
            for (const int step : fillSteps)
            {
                steps[3][step].store(true);
                stepVelocities[3][(size_t)step].store(0.88f);
            }
            commitPatternHistory();
            if (selectedVelocityRow == 3 &&
                (selectedVelocityStep == 11 || selectedVelocityStep == 13 || selectedVelocityStep == 15))
            {
                velocitySlider.setValue(
                    stepVelocities[3][(size_t)selectedVelocityStep].load() * 127.0f,
                    juce::dontSendNotification);
                updateVelocityLabel();
            }
            status.setText("Snare-Fill auf Steps 12, 14 und 16 ergänzt",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(snareFillButton);

        hiHatRollButton.setButtonText("HIHAT ROLL");
        hiHatRollButton.setTooltip("Erzeugt einen ansteigenden Hi-Hat-Roll auf den Steps 13 bis 16; Ctrl+Shift+Alt+H");
        hiHatRollButton.onClick = [this]
        {
            constexpr int rollSteps[] { 12, 13, 14, 15 };
            constexpr float rollVelocities[] { 0.68f, 0.76f, 0.84f, 0.92f };
            for (int i = 0; i < 4; ++i)
            {
                const int step = rollSteps[i];
                steps[2][step].store(true);
                stepVelocities[2][(size_t)step].store(rollVelocities[i]);
            }
            commitPatternHistory();
            if (selectedVelocityRow == 2 && selectedVelocityStep >= 12)
            {
                velocitySlider.setValue(
                    stepVelocities[2][(size_t)selectedVelocityStep].load() * 127.0f,
                    juce::dontSendNotification);
                updateVelocityLabel();
            }
            status.setText("Hi-Hat-Roll auf Steps 13 bis 16 ergänzt",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(hiHatRollButton);

        kickRollButton.setButtonText("KICK ROLL");
        kickRollButton.setTooltip("Erzeugt einen ansteigenden Kick-Roll auf den Steps 13 bis 16; Ctrl+Shift+Alt+K");
        kickRollButton.onClick = [this]
        {
            constexpr int rollSteps[] { 12, 13, 14, 15 };
            constexpr float rollVelocities[] { 0.62f, 0.70f, 0.79f, 0.90f };
            for (int i = 0; i < 4; ++i)
            {
                const int step = rollSteps[i];
                steps[0][step].store(true);
                stepVelocities[0][(size_t)step].store(rollVelocities[i]);
                if (stepButtons[0][step] != nullptr)
                    stepButtons[0][step]->setToggleState(true, juce::dontSendNotification);
            }
            commitPatternHistory();
            if (selectedVelocityRow == 0 && selectedVelocityStep >= 12)
            {
                velocitySlider.setValue(
                    stepVelocities[0][(size_t)selectedVelocityStep].load() * 127.0f,
                    juce::dontSendNotification);
                updateVelocityLabel();
            }
            status.setText("Kick-Roll auf Steps 13 bis 16 ergänzt",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(kickRollButton);

        clapFillButton.setButtonText("CLAP FILL");
        clapFillButton.setTooltip("Ergänzt einen ansteigenden Clap-Fill auf den Steps 9, 11, 13 und 15; Ctrl+Shift+Alt+B");
        clapFillButton.onClick = [this]
        {
            constexpr int fillSteps[] { 8, 10, 12, 14 };
            constexpr float fillVelocities[] { 0.70f, 0.78f, 0.87f, 0.96f };
            for (int i = 0; i < 4; ++i)
            {
                const int step = fillSteps[i];
                steps[1][step].store(true);
                stepVelocities[1][(size_t)step].store(fillVelocities[i]);
                if (stepButtons[1][step] != nullptr)
                    stepButtons[1][step]->setToggleState(true, juce::dontSendNotification);
            }
            commitPatternHistory();
            if (selectedVelocityRow == 1 &&
                (selectedVelocityStep == 8 || selectedVelocityStep == 10 ||
                 selectedVelocityStep == 12 || selectedVelocityStep == 14))
            {
                velocitySlider.setValue(
                    stepVelocities[1][(size_t)selectedVelocityStep].load() * 127.0f,
                    juce::dontSendNotification);
                updateVelocityLabel();
            }
            status.setText("Clap-Fill auf Steps 9, 11, 13 und 15 ergänzt",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(clapFillButton);

        discoGrooveButton.setButtonText("DISCO GROOVE");
        discoGrooveButton.setTooltip("Ersetzt das aktuelle Pattern durch Kick auf Vierteln, Clap und Snare auf 2 und 4 sowie Hi-Hat auf Achteln; Undo stellt das vorherige Pattern wieder her");
        discoGrooveButton.onClick = [this]
        {
            for (int row = 0; row < 4; ++row)
            {
                for (int step = 0; step < 16; ++step)
                {
                    steps[row][step].store(false);
                    stepVelocities[(size_t)row][(size_t)step].store(100.0f / 127.0f);
                }
            }

            constexpr int kickSteps[] { 0, 4, 8, 12 };
            constexpr int backbeatSteps[] { 4, 12 };
            for (const int step : kickSteps)
            {
                steps[0][step].store(true);
                stepVelocities[0][(size_t)step].store(0.92f);
            }
            for (const int step : backbeatSteps)
            {
                steps[1][step].store(true);
                stepVelocities[1][(size_t)step].store(0.82f);
                steps[3][step].store(true);
                stepVelocities[3][(size_t)step].store(0.88f);
            }
            for (int step = 0; step < 16; step += 2)
            {
                steps[2][step].store(true);
                stepVelocities[2][(size_t)step].store((step % 4 == 0) ? 0.76f : 0.58f);
            }

            for (int row = 0; row < 4; ++row)
                for (int step = 0; step < 16; ++step)
                    if (stepButtons[row][step] != nullptr)
                        stepButtons[row][step]->setToggleState(steps[row][step].load(),
                                                               juce::dontSendNotification);

            commitPatternHistory();
            velocitySlider.setValue(
                stepVelocities[(size_t)selectedVelocityRow][(size_t)selectedVelocityStep].load() * 127.0f,
                juce::dontSendNotification);
            updateVelocityLabel();
            status.setText("Disco-Groove erstellt: Four-on-the-floor, Backbeat und Achtel-Hi-Hats",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(discoGrooveButton);

        boomBapButton.setButtonText("BOOM BAP");
        boomBapButton.setTooltip("Ersetzt das Pattern durch einen Boom-Bap-Beat mit synkopierter Kick, Snare-Backbeat und Achtel-Hi-Hats; Undo stellt das vorherige Pattern wieder her");
        boomBapButton.onClick = [this]
        {
            for (int row = 0; row < 4; ++row)
            {
                for (int step = 0; step < 16; ++step)
                {
                    steps[row][step].store(false);
                    stepVelocities[(size_t)row][(size_t)step].store(100.0f / 127.0f);
                }
            }

            constexpr int kickSteps[] { 0, 6, 10, 14 };
            constexpr int snareSteps[] { 4, 12 };
            for (int i = 0; i < 4; ++i)
            {
                const int step = kickSteps[i];
                steps[0][step].store(true);
                stepVelocities[0][(size_t)step].store(
                    (i == 0) ? 0.96f : (i == 1 ? 0.72f : 0.84f));
            }
            for (const int step : snareSteps)
            {
                steps[1][step].store(true);
                stepVelocities[1][(size_t)step].store(0.88f);
                steps[3][step].store(true);
                stepVelocities[3][(size_t)step].store(0.82f);
            }
            for (int step = 0; step < 16; step += 2)
            {
                steps[2][step].store(true);
                stepVelocities[2][(size_t)step].store(
                    (step % 4 == 0) ? 0.72f : 0.48f);
            }

            for (int row = 0; row < 4; ++row)
                for (int step = 0; step < 16; ++step)
                    if (stepButtons[row][step] != nullptr)
                        stepButtons[row][step]->setToggleState(steps[row][step].load(),
                                                               juce::dontSendNotification);

            commitPatternHistory();
            velocitySlider.setValue(
                stepVelocities[(size_t)selectedVelocityRow][(size_t)selectedVelocityStep].load() * 127.0f,
                juce::dontSendNotification);
            updateVelocityLabel();
            status.setText("Boom-Bap-Groove erstellt: synkopierte Kick, Backbeat und Achtel-Hi-Hats",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(boomBapButton);

        trapGrooveButton.setButtonText("TRAP GROOVE");
        trapGrooveButton.setTooltip("Ersetzt das Pattern durch einen Trap-Beat mit synkopierter Kick, Half-Time-Snare und Hi-Hat-Rolls; Undo stellt das vorherige Pattern wieder her");
        trapGrooveButton.onClick = [this]
        {
            for (int row = 0; row < 4; ++row)
            {
                for (int step = 0; step < 16; ++step)
                {
                    steps[row][step].store(false);
                    stepVelocities[(size_t)row][(size_t)step].store(100.0f / 127.0f);
                }
            }

            constexpr int kickSteps[] { 0, 6, 10, 14 };
            for (int i = 0; i < 4; ++i)
            {
                const int step = kickSteps[i];
                steps[0][step].store(true);
                stepVelocities[0][(size_t)step].store(
                    (i == 0) ? 0.96f : (i == 1 ? 0.72f : 0.84f));
            }

            steps[1][8].store(true);
            stepVelocities[1][8].store(0.86f);
            steps[3][8].store(true);
            stepVelocities[3][8].store(0.90f);

            constexpr int hatSteps[] { 0, 2, 4, 6, 7, 8, 10, 12, 14, 15 };
            for (const int step : hatSteps)
            {
                steps[2][step].store(true);
                const bool rollHit = (step == 7 || step == 15);
                stepVelocities[2][(size_t)step].store(
                    rollHit ? 0.88f : ((step % 4 == 0) ? 0.76f : 0.54f));
            }

            for (int row = 0; row < 4; ++row)
                for (int step = 0; step < 16; ++step)
                    if (stepButtons[row][step] != nullptr)
                        stepButtons[row][step]->setToggleState(steps[row][step].load(),
                                                               juce::dontSendNotification);

            commitPatternHistory();
            velocitySlider.setValue(
                stepVelocities[(size_t)selectedVelocityRow][(size_t)selectedVelocityStep].load() * 127.0f,
                juce::dontSendNotification);
            updateVelocityLabel();
            status.setText("Trap-Groove erstellt: synkopierte Kick, Half-Time-Backbeat und Hi-Hat-Rolls",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(trapGrooveButton);

        ghostNotesButton.setButtonText("GHOST NOTES");
        ghostNotesButton.setTooltip("Ergänzt leise Snare-Ghost-Notes und Offbeat-Hi-Hats, ohne das Pattern zu löschen");
        ghostNotesButton.onClick = [this]
        {
            constexpr int snareGhostSteps[] { 2, 6 };
            for (const int step : snareGhostSteps)
            {
                steps[1][step].store(true);
                stepVelocities[1][(size_t)step].store(0.28f);
            }

            for (int step = 1; step < 16; step += 2)
            {
                steps[2][step].store(true);
                stepVelocities[2][(size_t)step].store(
                    (step == 7 || step == 15) ? 0.46f : 0.34f);
            }

            for (int row = 0; row < 4; ++row)
                for (int step = 0; step < 16; ++step)
                    if (stepButtons[row][step] != nullptr)
                        stepButtons[row][step]->setToggleState(steps[row][step].load(),
                                                               juce::dontSendNotification);

            commitPatternHistory();
            velocitySlider.setValue(
                stepVelocities[(size_t)selectedVelocityRow][(size_t)selectedVelocityStep].load() * 127.0f,
                juce::dontSendNotification);
            updateVelocityLabel();
            status.setText("Ghost Notes ergänzt: leise Snare-Schläge und Offbeat-Hi-Hats",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(ghostNotesButton);

        arpeggiateButton.setButtonText("ARP UP/DOWN");
        arpeggiateButton.setTooltip("Wandelt Piano-Roll-Akkorde in abwechselnde Aufwärts-/Abwärts-Arpeggios um; Einzelnoten bleiben unverändert");
        arpeggiateButton.onClick = [this]
        {
            const int count = pianoRoll.arpeggiateChords(1, 2);
            status.setText(count > 0
                ? "Wechsel-Arpeggio erzeugt: " + juce::String(count) + " Akkorde umgewandelt"
                : "Keine mehrstimmigen Akkorde im Piano Roll gefunden",
                juce::dontSendNotification);
        };
        addAndMakeVisible(arpeggiateButton);

        arpeggiateEighthButton.setButtonText("ARP 1/8");
        arpeggiateEighthButton.setTooltip("Erzeugt ein abwechselndes Aufwärts-/Abwärts-Arpeggio mit zwei Steps Abstand (Achtel); Einzelnoten bleiben unverändert");
        arpeggiateEighthButton.onClick = [this]
        {
            const int count = pianoRoll.arpeggiateChords(2, 2);
            status.setText(count > 0
                ? "Achtel-Arpeggio erzeugt: " + juce::String(count) + " Akkorde umgewandelt"
                : "Keine mehrstimmigen Akkorde im Piano Roll gefunden",
                juce::dontSendNotification);
        };
        addAndMakeVisible(arpeggiateEighthButton);

        arpeggiateQuarterButton.setButtonText("ARP 1/4");
        arpeggiateQuarterButton.setTooltip("Erzeugt ein abwechselndes Aufwärts-/Abwärts-Arpeggio mit vier Steps Abstand (Viertel); Einzelnoten bleiben unverändert");
        arpeggiateQuarterButton.onClick = [this]
        {
            const int count = pianoRoll.arpeggiateChords(4, 2);
            status.setText(count > 0
                ? "Viertel-Arpeggio erzeugt: " + juce::String(count) + " Akkorde umgewandelt"
                : "Keine mehrstimmigen Akkorde im Piano Roll gefunden",
                juce::dontSendNotification);
        };
        addAndMakeVisible(arpeggiateQuarterButton);

        pianoGateLabel.setText("NOTE GATE", juce::dontSendNotification);
        pianoGateLabel.setColour(juce::Label::textColourId, juce::Colour(0xffc5d2df));
        pianoGateLabel.setFont(juce::Font(11.0f, juce::Font::bold));
        pianoGateLabel.setTooltip("Globale Notenlänge der Piano-Roll-MIDI-Noten relativ zur Step-Dauer");
        addAndMakeVisible(pianoGateLabel);
        pianoGateSlider.setSliderStyle(juce::Slider::LinearHorizontal);
        pianoGateSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 48, 20);
        pianoGateSlider.setRange(10.0, 100.0, 1.0);
        pianoGateSlider.setTextValueSuffix(" %");
        pianoGateSlider.setValue(90.0, juce::dontSendNotification);
        pianoGateSlider.setTooltip("Piano-Roll-Notenlänge: 10–100 % eines Steps");
        pianoGateSlider.onValueChange = [this]
        {
            pianoNoteGate.store((float)pianoGateSlider.getValue() / 100.0f);
        };
        addAndMakeVisible(pianoGateSlider);

        stepPosition.setText("STEP: --", juce::dontSendNotification);
        stepPosition.setColour(juce::Label::textColourId, juce::Colour(0xff79dca5));
        stepPosition.setFont(juce::Font(14.0f, juce::Font::bold));
        addAndMakeVisible(stepPosition);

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

        velocityLabel.setText("VEL", juce::dontSendNotification);
        velocityLabel.setColour(juce::Label::textColourId, juce::Colours::white);
        velocityLabel.setTooltip("Anschlagstärke des ausgewählten Steps");
        addAndMakeVisible(velocityLabel);
        velocitySlider.setRange(1.0, 127.0, 1.0);
        velocitySlider.setValue(100.0, juce::dontSendNotification);
        velocitySlider.setSliderStyle(juce::Slider::LinearHorizontal);
        velocitySlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 42, 20);
        velocitySlider.setTooltip("Velocity für den ausgewählten Step (1–127)");
        velocitySlider.onValueChange = [this]
        {
            stepVelocities[(size_t)selectedVelocityRow][(size_t)selectedVelocityStep].store(
                (float)velocitySlider.getValue() / 127.0f);
            updateVelocityLabel();
        };
        velocitySlider.onDragEnd = [this] { commitPatternHistory(); };
        addAndMakeVisible(velocitySlider);
        updateVelocityLabel();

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
            for (auto& velocity : stepVelocities[row]) velocity.store(100.0f / 127.0f);

            channelLabels[row].setText(
                names[row], juce::dontSendNotification);
            channelLabels[row].setColour(
                juce::Label::textColourId,
                juce::Colours::white);
            addAndMakeVisible(channelLabels[row]);

            sampleButtons[row].setButtonText("WAV");
            sampleButtons[row].setTooltip("WAV-/Audiodatei für " + names[row] + " laden");
            sampleButtons[row].onClick = [this, row] { loadDrumSample(row); };
            addAndMakeVisible(sampleButtons[row]);

            previewButtons[row].setButtonText("TEST");
            previewButtons[row].setTooltip("Geladenes Sample / Drum-Sound probehören");
            previewButtons[row].onClick = [this, row]
            {
                if (plugin != nullptr)
                {
                    status.setText("Sample-Vorschau bitte ohne geladenes VST3 testen",
                                   juce::dontSendNotification);
                    return;
                }
                previewRequests[(size_t)row].store(true);
                status.setText("Drum-Vorschau wird abgespielt",
                               juce::dontSendNotification);
            };
            addAndMakeVisible(previewButtons[row]);

            pitchSliders[row].setRange(-24.0, 24.0, 1.0);
            pitchSliders[row].setValue(0.0, juce::dontSendNotification);
            pitchSliders[row].setTextBoxStyle(juce::Slider::TextBoxRight, false, 34, 22);
            pitchSliders[row].setTooltip(names[row] + " Pitch in Halbtönen");
            pitchSliders[row].onValueChange = [this, row]
            {
                const float semitones = (float)pitchSliders[row].getValue();
                pitchRatios[(size_t)row].store(std::pow(2.0f, semitones / 12.0f));
            };
            addAndMakeVisible(pitchSliders[row]);

            startSliders[row].setRange(0.0, 0.95, 0.0001);
            startSliders[row].setValue(0.0, juce::dontSendNotification);
            startSliders[row].setSliderStyle(juce::Slider::LinearHorizontal);
            startSliders[row].setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            startSliders[row].setTooltip(names[row] + " Sample-Start (%)");
            startSliders[row].onValueChange = [this, row]
            {
                const float start = (float)startSliders[row].getValue();
                const float end = (float)endSliders[row].getValue();
                if (start >= end - 0.0001f)
                    startSliders[row].setValue(juce::jmax(0.0f, end - 0.0001f), juce::dontSendNotification);
                sampleStart[(size_t)row].store((float)startSliders[row].getValue());
            };
            addAndMakeVisible(startSliders[row]);

            endSliders[row].setRange(0.05, 1.0, 0.0001);
            endSliders[row].setValue(1.0, juce::dontSendNotification);
            endSliders[row].setSliderStyle(juce::Slider::LinearHorizontal);
            endSliders[row].setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            endSliders[row].setTooltip(names[row] + " Sample-Ende (%)");
            endSliders[row].onValueChange = [this, row]
            {
                const float end = (float)endSliders[row].getValue();
                const float start = (float)startSliders[row].getValue();
                if (end <= start + 0.0001f)
                    endSliders[row].setValue(juce::jmin(1.0f, start + 0.0001f), juce::dontSendNotification);
                sampleEnd[(size_t)row].store((float)endSliders[row].getValue());
            };
            addAndMakeVisible(endSliders[row]);

            reverseButtons[row].setButtonText("REV");
            reverseButtons[row].setClickingTogglesState(true);
            reverseButtons[row].setTooltip(names[row] + " Sample rückwärts abspielen");
            reverseButtons[row].onClick = [this, row]
            {
                reverseSample[(size_t)row].store(reverseButtons[row].getToggleState());
            };
            addAndMakeVisible(reverseButtons[row]);

            chokeGroups[row].addItem("OFF", 1);
            for (int group = 1; group <= 4; ++group)
                chokeGroups[row].addItem("CH" + juce::String(group), group + 1);
            chokeGroups[row].setSelectedId(1, juce::dontSendNotification);
            chokeGroups[row].setTooltip(names[row] + " Choke-Gruppe");
            chokeGroups[row].onChange = [this, row]
            {
                chokeGroup[(size_t)row].store(chokeGroups[row].getSelectedId() - 1);
            };
            addAndMakeVisible(chokeGroups[row]);

            channelVolumes[row].setRange(0.0, 1.0, 0.01);
            channelVolumes[row].setValue(0.8, juce::dontSendNotification);
            channelVolumes[row].setSliderStyle(juce::Slider::LinearHorizontal);
            channelVolumes[row].setTextBoxStyle(
                juce::Slider::NoTextBox, false, 0, 0);
            channelVolumes[row].setTooltip(names[row] + " Lautstärke");
            channelVolumes[row].onValueChange = [this, row]
            {
                drumGain[(size_t)row].store(
                    (float)channelVolumes[row].getValue());
            };
            channelVolumes[row].onDragStart = [this] { beginMixerEdit(); };
            channelVolumes[row].onDragEnd = [this] { finishMixerEdit(); };
            addAndMakeVisible(channelVolumes[row]);

            trackSwingSliders[row].setRange(0.0, 0.45, 0.01);
            trackSwingSliders[row].setValue(0.0, juce::dontSendNotification);
            trackSwingSliders[row].setSliderStyle(juce::Slider::LinearHorizontal);
            trackSwingSliders[row].setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            trackSwingSliders[row].setTooltip(names[row] + " Swing: Verzögerung der Offbeat-16tel");
            trackSwingSliders[row].onValueChange = [this, row]
            {
                trackSwing[(size_t)row].store((float)trackSwingSliders[row].getValue());
            };
            addAndMakeVisible(trackSwingSliders[row]);

            panSliders[row].setRange(-1.0, 1.0, 0.01);
            panSliders[row].setValue(0.0, juce::dontSendNotification);
            panSliders[row].setSliderStyle(juce::Slider::LinearHorizontal);
            panSliders[row].setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
            panSliders[row].setTooltip(names[row] + " Panorama: links bis rechts");
            panSliders[row].onValueChange = [this, row]
            {
                drumPan[(size_t)row].store((float)panSliders[row].getValue());
            };
            panSliders[row].onDragStart = [this] { beginMixerEdit(); };
            panSliders[row].onDragEnd = [this] { finishMixerEdit(); };
            addAndMakeVisible(panSliders[row]);

            muteButtons[row].setButtonText("M");
            muteButtons[row].setClickingTogglesState(true);
            muteButtons[row].setTooltip(names[row] + " stummschalten");
            muteButtons[row].onClick = [this, row]
            {
                channelMute[(size_t)row].store(muteButtons[row].getToggleState());
                repaint();
            };
            addAndMakeVisible(muteButtons[row]);

            soloButtons[row].setButtonText("S");
            soloButtons[row].setClickingTogglesState(true);
            soloButtons[row].setTooltip(names[row] + " solo abhören");
            soloButtons[row].onClick = [this, row]
            {
                channelSolo[(size_t)row].store(soloButtons[row].getToggleState());
                repaint();
            };
            addAndMakeVisible(soloButtons[row]);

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
                    selectedVelocityRow = row;
                    selectedVelocityStep = col;
                    velocitySlider.setValue(
                        stepVelocities[(size_t)row][(size_t)col].load() * 127.0f,
                        juce::dontSendNotification);
                    updateVelocityLabel();
                    commitPatternHistory();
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
        initialisePatternHistory();
        patternBanks[0] = capturePatternSnapshot();
        patternBankValid[0] = true;
        updateVelocityLabel();

        sampleSelect.addItem("KICK", 1);
        sampleSelect.addItem("CLAP", 2);
        sampleSelect.addItem("HI-HAT", 3);
        sampleSelect.addItem("SNARE", 4);
        sampleSelect.setSelectedId(1, juce::dontSendNotification);
        sampleSelect.setTooltip("Kanal für die Wellenform-Ansicht auswählen");
        addAndMakeVisible(sampleSelect);

        wavePreviewButton.setButtonText("PREVIEW");
        wavePreviewButton.setTooltip("Ausgewähltes Sample mit aktuellem Start-/Endbereich probehören");
        wavePreviewButton.onClick = [this]
        {
            const int row = juce::jlimit(0, 3, sampleSelect.getSelectedId() - 1);
            if (samplePointers[(size_t)row].load() == nullptr)
            {
                status.setText("Für diesen Kanal ist kein Sample geladen",
                               juce::dontSendNotification);
                return;
            }
            if (plugin != nullptr)
            {
                status.setText("Sample-Vorschau bitte ohne geladenes VST3 testen",
                               juce::dontSendNotification);
                return;
            }
            previewRequests[(size_t)row].store(true);
            status.setText("Sample-Vorschau: " + sampleSelect.getText(),
                           juce::dontSendNotification);
        };
        addAndMakeVisible(wavePreviewButton);

        fadeInLabel.setText("FADE IN", juce::dontSendNotification);
        fadeInLabel.setColour(juce::Label::textColourId, juce::Colours::white);
        addAndMakeVisible(fadeInLabel);
        fadeInSlider.setRange(0.0, 1.0, 0.001);
        fadeInSlider.setValue(0.0, juce::dontSendNotification);
        fadeInSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 42, 20);
        fadeInSlider.setTooltip("Fade-in für das ausgewählte Sample (Sekunden)");
        fadeInSlider.onValueChange = [this]
        {
            const int row = juce::jlimit(0, 3, sampleSelect.getSelectedId() - 1);
            sampleFadeIn[(size_t)row].store((float)fadeInSlider.getValue());
        };
        addAndMakeVisible(fadeInSlider);

        fadeOutLabel.setText("FADE OUT", juce::dontSendNotification);
        fadeOutLabel.setColour(juce::Label::textColourId, juce::Colours::white);
        addAndMakeVisible(fadeOutLabel);
        fadeOutSlider.setRange(0.0, 2.0, 0.001);
        fadeOutSlider.setValue(0.0, juce::dontSendNotification);
        fadeOutSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 42, 20);
        fadeOutSlider.setTooltip("Fade-out vor dem Sample-Ende (Sekunden)");
        fadeOutSlider.onValueChange = [this]
        {
            const int row = juce::jlimit(0, 3, sampleSelect.getSelectedId() - 1);
            sampleFadeOut[(size_t)row].store((float)fadeOutSlider.getValue());
        };
        addAndMakeVisible(fadeOutSlider);

        fxTitle.setText("CHANNEL FX  |  SELECTED CHANNEL", juce::dontSendNotification);
        fxTitle.setFont(juce::Font(17.0f, juce::Font::bold));
        fxTitle.setColour(juce::Label::textColourId, juce::Colour(0xff79dca5));
        addAndMakeVisible(fxTitle);
        const juce::String fxNames[] { "DISTORTION", "DELAY WET", "REVERB WET" };
        for (int i = 0; i < 3; ++i)
        {
            fxLabels[i].setText(fxNames[i], juce::dontSendNotification);
            fxLabels[i].setColour(juce::Label::textColourId, juce::Colours::white);
            addAndMakeVisible(fxLabels[i]);
            fxSliders[i].setSliderStyle(juce::Slider::LinearHorizontal);
            fxSliders[i].setTextBoxStyle(juce::Slider::TextBoxRight, false, 48, 20);
            fxSliders[i].setRange(0.0, 1.0, 0.01);
            fxSliders[i].setValue(0.0, juce::dontSendNotification);
            fxSliders[i].setTooltip(i == 0 ? "Drive / Verzerrungsstärke" :
                                    i == 1 ? "Delay-Anteil (feste Zeit: 180 ms)" :
                                             "Reverb-Anteil (kurzer Raumhall)");
            fxSliders[i].onValueChange = [this, i]
            {
                const int row = juce::jlimit(0, 3, sampleSelect.getSelectedId() - 1);
                const float value = (float)fxSliders[i].getValue();
                if (i == 0) channelDistortion[(size_t)row].store(value);
                else if (i == 1) channelDelayWet[(size_t)row].store(value);
                else channelReverbWet[(size_t)row].store(value);
            };
            addAndMakeVisible(fxSliders[i]);
        }

        limiterButton.setButtonText("MASTER LIMITER");
        limiterButton.setClickingTogglesState(true);
        limiterButton.setToggleState(true, juce::dontSendNotification);
        limiterButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff267c57));
        limiterButton.onClick = [this]
        {
            masterLimiterEnabled.store(limiterButton.getToggleState());
        };
        addAndMakeVisible(limiterButton);

        limiterLabel.setText("CEILING", juce::dontSendNotification);
        limiterLabel.setColour(juce::Label::textColourId, juce::Colours::white);
        addAndMakeVisible(limiterLabel);
        limiterSlider.setSliderStyle(juce::Slider::LinearHorizontal);
        limiterSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 54, 20);
        limiterSlider.setRange(0.10, 1.00, 0.01);
        limiterSlider.setValue(0.90, juce::dontSendNotification);
        limiterSlider.setTextValueSuffix(" peak");
        limiterSlider.setTooltip("Maximaler Ausgangspegel bei aktiviertem Master-Limiter");
        limiterSlider.onValueChange = [this]
        {
            masterLimiterCeiling.store((float)limiterSlider.getValue());
        };
        addAndMakeVisible(limiterSlider);

        sampleSelect.onChange = [this]
        {
            const int row = juce::jlimit(0, 3, sampleSelect.getSelectedId() - 1);
            fadeInSlider.setValue(sampleFadeIn[(size_t)row].load(), juce::dontSendNotification);
            fadeOutSlider.setValue(sampleFadeOut[(size_t)row].load(), juce::dontSendNotification);
            fxSliders[0].setValue(channelDistortion[(size_t)row].load(), juce::dontSendNotification);
            fxSliders[1].setValue(channelDelayWet[(size_t)row].load(), juce::dontSendNotification);
            fxSliders[2].setValue(channelReverbWet[(size_t)row].load(), juce::dontSendNotification);
            repaint();
        };

        addAndMakeVisible(playlistGrid);
        playlistGrid.setLaneStateChangedCallback([this] { refreshPlaylistRuntimeLaneStates(); });
        refreshPlaylistRuntimeLaneStates();
        arrangerTitle.setText("SONG ARRANGER  |  8 PATTERN + SOUND SLOTS", juce::dontSendNotification);
        arrangerTitle.setFont(juce::Font(17.0f, juce::Font::bold));
        arrangerTitle.setColour(juce::Label::textColourId, juce::Colour(0xff79dca5));
        addAndMakeVisible(arrangerTitle);
        arrangerPlaybackLabel.setText("PLAYBACK: STOPPED", juce::dontSendNotification);
        arrangerPlaybackLabel.setColour(juce::Label::textColourId, juce::Colour(0xffaab7c5));
        arrangerPlaybackLabel.setFont(juce::Font(13.0f, juce::Font::bold));
        addAndMakeVisible(arrangerPlaybackLabel);

        for (int slot = 0; slot < 8; ++slot)
        {
            arrangerSlotButtons[slot].setButtonText("STORE " + juce::String(slot + 1));
            arrangerSlotButtons[slot].setTooltip("Pattern, Samples, Mixer und Effekte in diesem Song-Slot speichern");
            arrangerSlotButtons[slot].onClick = [this, slot]
            {
                recordArrangerUndoState();
                for (int row = 0; row < 4; ++row)
                    for (int step = 0; step < 16; ++step)
                        arrangerPatterns[(size_t)slot][(size_t)row][(size_t)step]
                            .store(steps[row][step].load());
                arrangerBpms[(size_t)slot].store(bpm.load());
                arrangerSwings[(size_t)slot].store(swing.load());
                captureSlotSoundState(slot);
                arrangerSlotStored[(size_t)slot].store(true);
                arrangerSlotButtons[slot].setButtonText("SLOT " + juce::String(slot + 1) + " ✓");
                arrangerHistoryActive = true;
                status.setText("Pattern in Song-Slot " + juce::String(slot + 1) + " gespeichert",
                               juce::dontSendNotification);
            };
            addAndMakeVisible(arrangerSlotButtons[slot]);

            arrangerRecallButtons[slot].setButtonText("LOAD " + juce::String(slot + 1));
            arrangerRecallButtons[slot].setTooltip("Pattern, Samples, Mixer und Effekte dieses Slots laden");
            arrangerRecallButtons[slot].onClick = [this, slot]
            {
                recallArrangerSlot(slot);
            };
            addAndMakeVisible(arrangerRecallButtons[slot]);

            arrangerClearButtons[slot].setButtonText("CLEAR " + juce::String(slot + 1));
            arrangerClearButtons[slot].setTooltip("Diesen Song-Slot leeren; mit Ctrl+Z wiederherstellbar");
            arrangerClearButtons[slot].onClick = [this, slot]
            {
                if (!arrangerSlotStored[(size_t)slot].load())
                {
                    status.setText("Slot " + juce::String(slot + 1) + " ist bereits leer",
                                   juce::dontSendNotification);
                    return;
                }
                clearArrangerSlot(slot);
            };
            addAndMakeVisible(arrangerClearButtons[slot]);

            arrangerDuplicateButtons[slot].setButtonText("DUPLICATE");
            arrangerDuplicateButtons[slot].setTooltip("Diesen Slot in den nächsten freien Song-Slot kopieren");
            arrangerDuplicateButtons[slot].onClick = [this, slot]
            {
                duplicateArrangerSlot(slot);
            };
            addAndMakeVisible(arrangerDuplicateButtons[slot]);

            arrangerMoveLeftButtons[slot].setButtonText("◀");
            arrangerMoveLeftButtons[slot].setTooltip("Diesen Slot in der Song-Reihenfolge nach links verschieben");
            arrangerMoveLeftButtons[slot].onClick = [this, slot] { moveArrangerSlot(slot, -1); };
            addAndMakeVisible(arrangerMoveLeftButtons[slot]);

            arrangerMoveRightButtons[slot].setButtonText("▶");
            arrangerMoveRightButtons[slot].setTooltip("Diesen Slot in der Song-Reihenfolge nach rechts verschieben");
            arrangerMoveRightButtons[slot].onClick = [this, slot] { moveArrangerSlot(slot, 1); };
            addAndMakeVisible(arrangerMoveRightButtons[slot]);

            arrangerPlaySlotButtons[slot].setButtonText("PLAY SLOT");
            arrangerPlaySlotButtons[slot].setTooltip("Nur diesen Song-Slot einmal abspielen");
            arrangerPlaySlotButtons[slot].setColour(juce::TextButton::buttonColourId,
                                                     juce::Colour(0xff267c57));
            arrangerPlaySlotButtons[slot].onClick = [this, slot] { startArrangerSlot(slot); };
            addAndMakeVisible(arrangerPlaySlotButtons[slot]);
        }

        playSongButton.setButtonText("PLAY SONG");
        playSongButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff267c57));
        playSongButton.onClick = [this] { startArranger(); };
        addAndMakeVisible(playSongButton);

        loopSongButton.setButtonText("LOOP: OFF");
        loopSongButton.setClickingTogglesState(true);
        loopSongButton.onClick = [this]
        {
            arrangerLoop.store(loopSongButton.getToggleState());
            loopSongButton.setButtonText(arrangerLoop.load() ? "LOOP: ON" : "LOOP: OFF");
        };
        addAndMakeVisible(loopSongButton);

        saveSongButton.setButtonText("SAVE SONG");
        saveSongButton.setTooltip("Alle acht Arranger-Slots als Song-Datei speichern");
        saveSongButton.onClick = [this] { saveSong(); };
        addAndMakeVisible(saveSongButton);

        loadSongButton.setButtonText("LOAD SONG");
        loadSongButton.setTooltip("Arranger-Slots aus einer MintStudio-Song-Datei laden");
        loadSongButton.onClick = [this] { loadSong(); };
        addAndMakeVisible(loadSongButton);

        exportWavButton.setButtonText("EXPORT WAV");
        exportWavButton.setTooltip("Aktuelles 16-Step-Pattern vier Takte lang als Stereo-WAV exportieren");
        exportWavButton.onClick = [this] { exportCurrentPatternWav(); };
        addAndMakeVisible(exportWavButton);

        exportSongButton.setButtonText("EXPORT SONG");
        exportSongButton.setTooltip("Alle gespeicherten Arranger-Slots nacheinander als eine WAV-Datei rendern");
        exportSongButton.onClick = [this] { exportArrangerSongWav(); };
        addAndMakeVisible(exportSongButton);

        recordButton.setButtonText("RECORD LIVE");
        recordButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff8b3038));
        recordButton.setTooltip("Master-Ausgang live als Stereo-WAV aufnehmen; erneuter Klick beendet die Aufnahme; Ctrl+Shift+Alt+O schaltet die Aufnahme um");
        recordButton.onClick = [this]
        {
            if (recordingActive.load())
                stopLiveRecording();
            else
                startLiveRecording();
        };
        addAndMakeVisible(recordButton);

        recordingInfo.setText("LIVE RECORDING: bereit", juce::dontSendNotification);
        recordingInfo.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
        addAndMakeVisible(recordingInfo);

        recordingThread.startThread();

        setWantsKeyboardFocus(true);

        volume.setRange(0.0, 1.0, 0.01);
        volume.setValue(0.8);
        volume.onValueChange = [this]
        {
            gain.store((float) volume.getValue());
        };
        volume.onDragStart = [this] { beginMixerEdit(); };
        volume.onDragEnd = [this] { finishMixerEdit(); };
        addAndMakeVisible(volume);

        keyboard.setAvailableRange(36, 96);
        addAndMakeVisible(keyboard);
        addAndMakeVisible(pianoRoll);
        addAndMakeVisible(masterAutomation);

        automationRateLabel.setText("RATE", juce::dontSendNotification);
        automationRateLabel.setColour(juce::Label::textColourId, juce::Colours::white);
        addAndMakeVisible(automationRateLabel);
        automationRateSlider.setRange(0.10, 8.0, 0.05);
        automationRateSlider.setValue(1.0, juce::dontSendNotification);
        automationRateSlider.setDoubleClickReturnValue(1.0, true);
        automationRateSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 48, 22);
        automationRateSlider.setTooltip("Geschwindigkeit der Master-Automationskurve: 0.10x bis 8.00x. Doppelklick oder Ctrl+Shift+R setzt auf 1.00x zurück. Ctrl+Shift+1..6: 0.50x, 1.00x, 2.00x, 4.00x, 0.25x, 8.00x. Ctrl+Shift+Pfeil hoch/runter: Rate fein einstellen. Ctrl+Shift+Pos1: Minimum, Ctrl+Shift+Ende: Maximum.");
        automationRateSlider.onValueChange = [this]
        {
            masterAutomationRate.store((float)automationRateSlider.getValue());
            status.setText("Master-Automation Rate: " + juce::String(automationRateSlider.getValue(), 2) + "x",
                          juce::dontSendNotification);
        };
        addAndMakeVisible(automationRateSlider);

        const juce::String automationPresetNames[5] { "FLAT", "FADE IN", "FADE OUT", "PUMP", "INVERT" };
        for (int i = 0; i < 5; ++i)
        {
            automationPresetButtons[i].setButtonText(automationPresetNames[i]);
            automationPresetButtons[i].setTooltip(i == 4
                ? "Master-Automationskurve umkehren: 100 % wird 0 %, 0 % wird 100 %"
                : (i == 0 ? "Master-Automation auf 100 % setzen; Ctrl+Shift+Alt+D"
                          : "Master-Automation-Preset anwenden: " + automationPresetNames[i] + (i >= 1 && i <= 4 ? "; Ctrl+Shift+Alt+F" + juce::String(i) : juce::String())));
            automationPresetButtons[i].onClick = [this, i, automationPresetNames]
            {
                masterAutomation.applyPreset(i);
                status.setText(i == 4 ? "Master-Automationskurve invertiert"
                                      : "Master-Automation: " + automationPresetNames[i],
                               juce::dontSendNotification);
            };
            addAndMakeVisible(automationPresetButtons[i]);
        }

        copyAutomationButton.setButtonText("COPY CURVE");
        copyAutomationButton.setTooltip("Aktuelle 16-Punkte-Masterkurve kopieren; Ctrl+Shift+Alt+Q");
        copyAutomationButton.onClick = [this]
        {
            masterAutomationClipboard = masterAutomation.getPointValues();
            hasMasterAutomationClipboard = masterAutomationClipboard.size() == 16;
            status.setText(hasMasterAutomationClipboard ? "Master-Automationskurve kopiert" : "Kurve konnte nicht kopiert werden",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(copyAutomationButton);

        pasteAutomationButton.setButtonText("PASTE CURVE");
        pasteAutomationButton.setTooltip("Zuvor kopierte 16-Punkte-Masterkurve einsetzen; Ctrl+Shift+Alt+E");
        pasteAutomationButton.onClick = [this]
        {
            if (!hasMasterAutomationClipboard || masterAutomationClipboard.size() != 16)
            {
                status.setText("Noch keine Master-Automationskurve kopiert", juce::dontSendNotification);
                return;
            }
            masterAutomation.setPointValues(masterAutomationClipboard);
            status.setText("Master-Automationskurve eingefügt", juce::dontSendNotification);
        };
        addAndMakeVisible(pasteAutomationButton);

        reverseAutomationButton.setButtonText("REVERSE CURVE");
        reverseAutomationButton.setTooltip("Kehrt die zeitliche Reihenfolge der 16 Master-Automationspunkte um");
        reverseAutomationButton.onClick = [this]
        {
            masterAutomation.reverseCurve();
            status.setText("Zeitliche Reihenfolge der Master-Automation umgekehrt",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(reverseAutomationButton);

        rotateAutomationLeftButton.setButtonText("ROTATE LEFT");
        rotateAutomationLeftButton.setTooltip("Verschiebt alle 16 Automationspunkte um einen Schritt nach links");
        rotateAutomationLeftButton.onClick = [this]
        {
            masterAutomation.rotateCurve(1);
            status.setText("Master-Automationskurve um einen Schritt nach links verschoben",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(rotateAutomationLeftButton);

        rotateAutomationRightButton.setButtonText("ROTATE RIGHT");
        rotateAutomationRightButton.setTooltip("Verschiebt alle 16 Automationspunkte um einen Schritt nach rechts");
        rotateAutomationRightButton.onClick = [this]
        {
            masterAutomation.rotateCurve(-1);
            status.setText("Master-Automationskurve um einen Schritt nach rechts verschoben",
                           juce::dontSendNotification);
        };
        addAndMakeVisible(rotateAutomationRightButton);

        automationSmoothButton.setClickingTogglesState(true);
        automationSmoothButton.setButtonText("LINEAR");
        automationSmoothButton.setTooltip("Interpolationsart der Master-Automation umschalten: LINEAR oder SMOOTH; Ctrl+Shift+Alt+S");
        automationSmoothButton.onClick = [this]
        {
            const bool smooth = automationSmoothButton.getToggleState();
            masterAutomation.setSmoothInterpolation(smooth);
            automationSmoothButton.setButtonText(smooth ? "SMOOTH" : "LINEAR");
            status.setText(smooth ? "Master-Automation: Smooth" : "Master-Automation: Linear",
                           juce::dontSendNotification);
        };
        automationSmoothButton.setTooltip("Interpolationsart der Master-Automation umschalten: LINEAR oder SMOOTH; Ctrl+Shift+Alt+S oder F12");
        addAndMakeVisible(automationSmoothButton);

        formats.addDefaultFormats();
        sampleFormats.registerBasicFormats();

        setSize(1440, 1810);
        setAudioChannels(0, 2);
        startTimerHz(30);
    }

    ~MintStudio() override
    {
        stopTimer();
        shutdownAudio();
        stopLiveRecording();
        recordingThread.stopThread(5000);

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
        // Effekt-Delayzeiten haengen nur von der Samplerate ab. Einmal beim
        // Audio-Setup berechnen statt die identischen Grenzen pro Block erneut.
        for (int row = 0; row < 4; ++row)
        {
            const size_t index = (size_t)row;
            delayLengthSamples[index] = juce::jlimit(1, (int)delayBuffers[index].size() - 1,
                (int)(sampleRate * 0.180));
            reverbLengthSamples[index] = juce::jlimit(1, (int)reverbBuffers[index].size() - 1,
                (int)(sampleRate * 0.079));
        }
        audioClock.store(0);
        resetSequence.store(true);
        for (auto& laneNotes : playlistPendingNoteOff) laneNotes.fill(-1);
        for (auto& laneChannels : playlistPendingNoteOffChannel) laneChannels.fill(1);
        for (auto& channel : delayBuffers) channel.fill(0.0f);
        for (auto& channel : reverbBuffers) channel.fill(0.0f);
        delayWritePositions.fill(0);
        reverbWritePositions.fill(0);

        // MIDI-Speicher vor dem Start des Audio-Callbacks reservieren.
        // Der Puffer bleibt danach bestehen und wird pro Block nur geleert.
        midiBuffer.ensureSize(65536);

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
        // Verhindert CPU-Spitzen durch Denormal-Zahlen in leisen DSP-Ausklangphasen.
        juce::ScopedNoDenormals noDenormals;
        info.clearActiveBufferRegion();

        juce::AudioBuffer<float> buffer(
            info.buffer->getArrayOfWritePointers(),
            info.buffer->getNumChannels(),
            info.startSample,
            info.numSamples);

        // Wiederverwendeter MIDI-Puffer: keine Neuallokation pro Audioblock.
        auto& midi = midiBuffer;
        midi.clear();

        midiState.processNextMidiBuffer(
            midi, 0, info.numSamples, true);

        const int64_t blockStart = audioClock.load();
        const int64_t blockEnd = blockStart + info.numSamples;

        // Transport- und Timing-Parameter bleiben innerhalb eines Blocks stabil.
        const bool playingForBlock = playing.load();
        const bool playlistPlaybackForBlock = playlistPlayback.load();
        const double bpmForBlock = bpm.load();
        const double swingForBlock = (double)swing.load();

        // Feste Stack-Puffer: keine dynamischen Allokationen im Audio-Callback.
        // Mehr Reserve fuer dichte Triggerfolgen bei kleinen Audiobloecken.
        std::array<int, 256> synthTriggerOffsets {};
        std::array<int, 256> synthTriggerRows {};
        std::array<float, 256> synthTriggerVelocities {};
        std::array<int, 256> metronomeTriggerOffsets {};
        std::array<bool, 256> metronomeAccents {};
        int metronomeTriggerCount = 0;
        std::array<bool, 4> audibleChannels {};
        bool anyChannelSolo = false;
        for (int row = 0; row < 4; ++row)
            anyChannelSolo = anyChannelSolo || channelSolo[(size_t)row].load();
        for (int row = 0; row < 4; ++row)
            audibleChannels[(size_t)row] = !channelMute[(size_t)row].load()
                && (!anyChannelSolo || channelSolo[(size_t)row].load());

        // Auch Lane-Mute/Solo-Zustaende einmal pro Block erfassen, damit
        // Note-Off-Verwaltung und Trigger-Erzeugung denselben Snapshot nutzen.
        std::array<bool, PlaylistGridComponent::trackCount> audiblePlaylistLanes {};
        for (int lane = 0; lane < PlaylistGridComponent::trackCount; ++lane)
            audiblePlaylistLanes[(size_t)lane] =
                playlistRuntimeLaneAudible[(size_t)lane].load();

        // Metronom-Schalter als Block-Snapshot verwenden: konsistenter Zustand
        // fuer Trigger-Erzeugung und Klick-Ausgabe innerhalb desselben Blocks.
        const bool metronomeEnabledForBlock = metronomeEnabled.load();
        const bool playlistSilenceBarForBlock = playlistSilenceBar.load();
        const float pianoNoteGateForBlock =
            juce::jlimit(0.10f, 1.0f, pianoNoteGate.load());
        int synthTriggerCount = 0;

        for (int row = 0; row < 4; ++row)
            if (previewRequests[(size_t)row].exchange(false) && audibleChannels[(size_t)row])
                triggerDrum(row);

        if (resetSequence.exchange(false))
        {
            // Beim Zurücksetzen laufende MIDI-Noten gezielt beenden, bevor
            // ihre internen Note-Off-Timer verworfen werden. Die Kanäle werden
            // aus den tatsächlich offenen Noten ermittelt, damit fremde
            // MIDI-Kanäle nicht unnötig stummgeschaltet werden.
            std::array<bool, 17> channelsWithPendingNotes {};
            for (int row = 0; row < 4; ++row)
                if (pendingNoteOff[(size_t)row] >= 0)
                    channelsWithPendingNotes[1] = true;
            for (int row = 0; row < 24; ++row)
                if (pianoPendingNoteOff[(size_t)row] >= 0)
                    channelsWithPendingNotes[1] = true;
            for (int lane = 0; lane < PlaylistGridComponent::trackCount; ++lane)
                for (int row = 0; row < 4; ++row)
                    if (playlistPendingNoteOff[(size_t)lane][(size_t)row] >= 0)
                    {
                        const int channel = juce::jlimit(1, 16,
                            playlistPendingNoteOffChannel[(size_t)lane][(size_t)row]);
                        channelsWithPendingNotes[(size_t)channel] = true;
                    }
            for (int channel = 1; channel <= 16; ++channel)
            {
                if (channelsWithPendingNotes[(size_t)channel])
                    midi.addEvent(juce::MidiMessage::allNotesOff(channel), 0);
            }

            currentStep = 0;
            playheadStep.store(0);
            nextStepSample = blockStart;

            for (auto& noteOff : pendingNoteOff)
                noteOff = -1;
            for (auto& laneNotes : playlistPendingNoteOff)
                laneNotes.fill(-1);
            for (auto& noteOff : pianoPendingNoteOff)
                noteOff = -1;
            for (auto& triggerSample : pendingTrackTriggerSample)
                triggerSample = -1;
        }

        // Mute/Solo-Wechsel werden als einmalige Stop-Anforderung uebergeben.
        // Dadurch geht ein kurzer Mute-Impuls nicht verloren, wenn die Lane
        // vor dem naechsten Audio-Callback bereits wieder aktiviert wird.
        for (int lane = 0; lane < PlaylistGridComponent::trackCount; ++lane)
        {
            if (playlistRuntimeLaneStopRequested[(size_t)lane].exchange(false))
            {
                for (int row = 0; row < 4; ++row)
                {
                    auto& due = playlistPendingNoteOff[(size_t)lane][(size_t)row];
                    if (due >= 0)
                    {
                        midi.addEvent(juce::MidiMessage::noteOff(
                            playlistPendingNoteOffChannel[(size_t)lane][(size_t)row],
                            playlistPendingNotePitch[(size_t)lane][(size_t)row]), 0);
                        due = -1;
                    }
                }
            }
        }

        if (playingForBlock && sampleRate > 0.0)
        {
            const double stepLength =
                sampleRate * 60.0 / bpmForBlock / 4.0;

            for (int row = 0; row < 24; ++row)
            {
                const int64_t due = pianoPendingNoteOff[(size_t)row];
                // Verspaetete Note-Offs werden am Blockanfang nachgeholt,
                // statt bei einem Sprung der Audio-Clock dauerhaft haengen zu bleiben.
                if (due >= 0 && due < blockEnd)
                {
                    const int eventOffset = (int)juce::jlimit<int64_t>(
                        0, (int64_t)info.numSamples - 1, due - blockStart);
                    midi.addEvent(juce::MidiMessage::noteOff(1, 71 - row),
                                  eventOffset);
                    pianoPendingNoteOff[(size_t)row] = -1;
                }
            }

            for (int row = 0; row < 4; ++row)
            {
                // Offene Playlist-Noten immer verwalten – auch dann, wenn
                // Playlist-Wiedergabe zwischen zwei Audio-Bloecken endet.
                // Andernfalls koennen Noten beim Wechsel zur Pattern-Wiedergabe
                // oder beim Deaktivieren der Playlist haengen bleiben.
                for (int lane = 0; lane < PlaylistGridComponent::trackCount; ++lane)
                {
                    auto& due = playlistPendingNoteOff[(size_t)lane][(size_t)row];
                    if (due >= 0 && (!playlistPlaybackForBlock
                        || !audiblePlaylistLanes[(size_t)lane]))
                    {
                        midi.addEvent(juce::MidiMessage::noteOff(
                            playlistPendingNoteOffChannel[(size_t)lane][(size_t)row],
                            playlistPendingNotePitch[(size_t)lane][(size_t)row]), 0);
                        due = -1;
                    }
                    else if (due >= 0 && due < blockEnd)
                    {
                        const int eventOffset = (int)juce::jlimit<int64_t>(
                            0, (int64_t)info.numSamples - 1, due - blockStart);
                        midi.addEvent(juce::MidiMessage::noteOff(
                            playlistPendingNoteOffChannel[(size_t)lane][(size_t)row],
                            playlistPendingNotePitch[(size_t)lane][(size_t)row]), eventOffset);
                        due = -1;
                    }
                }

                if (!playlistPlaybackForBlock
                    && pendingNoteOff[(size_t)row] >= 0
                    && pendingNoteOff[(size_t)row] < blockEnd)
                {
                    const int eventOffset = (int)juce::jlimit<int64_t>(
                        0, (int64_t)info.numSamples - 1,
                        pendingNoteOff[(size_t)row] - blockStart);
                    midi.addEvent(juce::MidiMessage::noteOff(1, drumNotes[row]),
                                  eventOffset);
                    pendingNoteOff[(size_t)row] = -1;
                }
            }

            for (int row = 0; row < 4; ++row)
            {
                const int64_t due = pendingTrackTriggerSample[(size_t)row];
                if (due >= 0 && due < blockEnd)
                {
                    const int eventOffset = (int)juce::jlimit<int64_t>(
                        0, (int64_t)info.numSamples - 1, due - blockStart);
                    const int step = pendingTrackTriggerStep[(size_t)row];
                    const float velocity = pendingTrackTriggerVelocity[(size_t)row];
                    if (audibleChannels[(size_t)row])
                    {
                        if (playlistPlaybackForBlock)
                        {
                            const int bar = juce::jlimit(0, PlaylistGridComponent::barCount - 1,
                                                         playlistPlaybackBar.load());
                            for (int lane = 0; lane < PlaylistGridComponent::trackCount; ++lane)
                            {
                                if (!playlistRuntimeClips[(size_t)lane][(size_t)bar].load()
                                    || !arrangerPatterns[(size_t)lane][(size_t)row][(size_t)step].load())
                                    continue;
                                const float laneVelocity = juce::jlimit(0.01f, 1.0f,
                                    0.80f
                                    * playlistRuntimeLaneGain[(size_t)lane].load());
                                const int panValue = juce::jlimit(0, 127,
                                    64 + (int)std::round(playlistRuntimeLanePan[(size_t)lane].load() * 0.63f));
                                const int channelVolume = juce::jlimit(0, 127,
                                    (int)std::round(playlistRuntimeLaneGain[(size_t)lane].load() * 127.0f));
                                midi.addEvent(juce::MidiMessage::controllerEvent(playlistRuntimeLaneMidiChannel[(size_t)lane].load(), 7, channelVolume), eventOffset);
                                midi.addEvent(juce::MidiMessage::controllerEvent(playlistRuntimeLaneMidiChannel[(size_t)lane].load(), 10, panValue), eventOffset);
                                midi.addEvent(juce::MidiMessage::programChange(playlistRuntimeLaneMidiChannel[(size_t)lane].load(),
                                    playlistRuntimeLaneProgram[(size_t)lane].load()), eventOffset);
                                const int lanePitch = juce::jlimit(0, 127, drumNotes[row] + playlistRuntimeLaneTranspose[(size_t)lane].load());
                                playlistPendingNotePitch[(size_t)lane][(size_t)row] = lanePitch;
                                playlistPendingNoteOffChannel[(size_t)lane][(size_t)row] =
                                    playlistRuntimeLaneMidiChannel[(size_t)lane].load();
                                midi.addEvent(juce::MidiMessage::noteOn(playlistRuntimeLaneMidiChannel[(size_t)lane].load(), lanePitch,
                                    (juce::uint8)juce::jlimit(1, 127, (int)std::round(laneVelocity * 127.0f))),
                                    eventOffset);
                                playlistPendingNoteOff[(size_t)lane][(size_t)row] =
                                    due + (int64_t)(stepLength * 0.45);
                            }
                        }
                        else
                            midi.addEvent(juce::MidiMessage::noteOn(1, drumNotes[row],
                                (juce::uint8)juce::jlimit(1, 127, (int)std::round(velocity * 127.0f))), eventOffset);
                        if (synthTriggerCount < (int)synthTriggerOffsets.size())
                        {
                            synthTriggerOffsets[(size_t)synthTriggerCount] = eventOffset;
                            synthTriggerRows[(size_t)synthTriggerCount] = row;
                            synthTriggerVelocities[(size_t)synthTriggerCount] = velocity;
                            ++synthTriggerCount;
                        }
                    }
                    if (!playlistPlaybackForBlock)
                        pendingNoteOff[(size_t)row] = due + (int64_t)(stepLength * 0.45);
                    pendingTrackTriggerSample[(size_t)row] = -1;
                }
            }

            while (nextStepSample < blockEnd)
            {
                const int offset =
                    (int)(nextStepSample - blockStart);

                for (int row = 0; row < 4; ++row)
                {
                    if (steps[row][currentStep].load() && audibleChannels[(size_t)row])
                    {
                        const float velocity = stepVelocities[(size_t)row][(size_t)currentStep].load();
                        const double rowDelay = (currentStep % 2 == 1)
                            ? (double)trackSwing[(size_t)row].load() * stepLength : 0.0;
                        const int64_t dueSample = nextStepSample + (int64_t)rowDelay;
                        if (dueSample < blockEnd)
                        {
                            const int rowOffset = juce::jlimit(0, info.numSamples - 1,
                                (int)(dueSample - blockStart));
                            if (playlistPlaybackForBlock)
                            {
                                const int bar = juce::jlimit(0, PlaylistGridComponent::barCount - 1,
                                                             playlistPlaybackBar.load());
                                for (int lane = 0; lane < PlaylistGridComponent::trackCount; ++lane)
                                {
                                    if (!playlistRuntimeClips[(size_t)lane][(size_t)bar].load()
                                        || !arrangerPatterns[(size_t)lane][(size_t)row][(size_t)currentStep].load())
                                        continue;
                                    const float laneVelocity = juce::jlimit(0.01f, 1.0f,
                                        0.80f
                                        * playlistRuntimeLaneGain[(size_t)lane].load());
                                    const int panValue = juce::jlimit(0, 127,
                                        64 + (int)std::round(playlistRuntimeLanePan[(size_t)lane].load() * 0.63f));
                                    const int channelVolume = juce::jlimit(0, 127,
                                        (int)std::round(playlistRuntimeLaneGain[(size_t)lane].load() * 127.0f));
                                    midi.addEvent(juce::MidiMessage::controllerEvent(playlistRuntimeLaneMidiChannel[(size_t)lane].load(), 7, channelVolume), rowOffset);
                                    midi.addEvent(juce::MidiMessage::controllerEvent(playlistRuntimeLaneMidiChannel[(size_t)lane].load(), 10, panValue), rowOffset);
                                    midi.addEvent(juce::MidiMessage::programChange(playlistRuntimeLaneMidiChannel[(size_t)lane].load(),
                                        playlistRuntimeLaneProgram[(size_t)lane].load()), rowOffset);
                                    const int lanePitch = juce::jlimit(0, 127, drumNotes[row] + playlistRuntimeLaneTranspose[(size_t)lane].load());
                                    playlistPendingNotePitch[(size_t)lane][(size_t)row] = lanePitch;
                                    playlistPendingNoteOffChannel[(size_t)lane][(size_t)row] =
                                        playlistRuntimeLaneMidiChannel[(size_t)lane].load();
                                    midi.addEvent(juce::MidiMessage::noteOn(playlistRuntimeLaneMidiChannel[(size_t)lane].load(), lanePitch,
                                        (juce::uint8)juce::jlimit(1, 127, (int)std::round(laneVelocity * 127.0f))),
                                        rowOffset);
                                    playlistPendingNoteOff[(size_t)lane][(size_t)row] =
                                        dueSample + (int64_t)(stepLength * 0.45);
                                }
                            }
                            else
                                midi.addEvent(juce::MidiMessage::noteOn(1, drumNotes[row],
                                    (juce::uint8)juce::jlimit(1, 127,
                                        (int)std::round(velocity * 127.0f))), rowOffset);
                            if (synthTriggerCount < (int)synthTriggerOffsets.size())
                            {
                                synthTriggerOffsets[(size_t)synthTriggerCount] = rowOffset;
                                synthTriggerRows[(size_t)synthTriggerCount] = row;
                                synthTriggerVelocities[(size_t)synthTriggerCount] = velocity;
                                ++synthTriggerCount;
                            }
                            if (!playlistPlaybackForBlock)
                                pendingNoteOff[(size_t)row] = dueSample + (int64_t)(stepLength * 0.45);
                        }
                        else
                        {
                            pendingTrackTriggerSample[(size_t)row] = dueSample;
                            pendingTrackTriggerStep[(size_t)row] = currentStep;
                            pendingTrackTriggerVelocity[(size_t)row] = velocity;
                        }
                    }
                }

                for (int pitchRow = 0; pitchRow < 24; ++pitchRow)
                {
                    if (!playlistSilenceBarForBlock && pianoRoll.isNoteActive(pitchRow, currentStep))
                    {
                        const int midiNote = 71 - pitchRow;
                        const float noteVelocity = pianoRoll.getNoteVelocity(pitchRow, currentStep);
                        midi.addEvent(juce::MidiMessage::noteOn(1, midiNote,
                            (juce::uint8)juce::jlimit(1, 127,
                                (int)std::round(noteVelocity * 127.0f))), offset);
                        const float gate = pianoNoteGateForBlock;
                        const float noteLength = juce::jlimit(0.25f,
                            (float)(16 - currentStep), pianoRoll.getNoteLength(pitchRow, currentStep));
                        // Der bisherige Gate-Zeitpunkt bleibt bei 1 Step unverändert;
                        // längere Noten verlängern ihn um die zusätzlichen Steps.
                        const double duration = (double)stepLength *
                            (gate + juce::jmax(0.0f, noteLength - 1.0f));
                        pianoPendingNoteOff[(size_t)pitchRow] =
                            nextStepSample + (int64_t)duration;
                    }
                }

                const int playedStep = currentStep;
                playheadStep.store(playedStep);
                if (metronomeEnabledForBlock && (playedStep % 4) == 0
                    && metronomeTriggerCount < (int)metronomeTriggerOffsets.size())
                {
                    metronomeTriggerOffsets[(size_t)metronomeTriggerCount] =
                        juce::jlimit(0, info.numSamples - 1, offset);
                    metronomeAccents[(size_t)metronomeTriggerCount] = (playedStep == 0);
                    ++metronomeTriggerCount;
                }
                currentStep = (currentStep + 1) % 16;
                if (currentStep == 0)
                    advanceArrangerAtBarBoundary();

                // Der erste Schritt eines Paares wird verlängert,
                // der zweite verkürzt: Das mittlere Tempo bleibt konstant.
                const double swingAmount = swingForBlock;
                const double timingFactor = (playedStep % 2 == 0)
                    ? (1.0 + swingAmount) : (1.0 - swingAmount);
                nextStepSample += (int64_t)(stepLength * timingFactor);
            }
        }
        else if (!playingForBlock)
        {
            for (int row = 0; row < 24; ++row)
            {
                if (pianoPendingNoteOff[(size_t)row] >= 0)
                {
                    midi.addEvent(juce::MidiMessage::noteOff(1, 71 - row), 0);
                    pianoPendingNoteOff[(size_t)row] = -1;
                }
            }
            for (int row = 0; row < 4; ++row)
            {
                if (pendingNoteOff[(size_t)row] >= 0)
                {
                    midi.addEvent(juce::MidiMessage::noteOff(1, drumNotes[row]), 0);
                    pendingNoteOff[(size_t)row] = -1;
                }
                for (int lane = 0; lane < PlaylistGridComponent::trackCount; ++lane)
                {
                    auto& due = playlistPendingNoteOff[(size_t)lane][(size_t)row];
                    if (due >= 0)
                    {
                        midi.addEvent(juce::MidiMessage::noteOff(playlistPendingNoteOffChannel[(size_t)lane][(size_t)row], playlistPendingNotePitch[(size_t)lane][(size_t)row]), 0);
                        due = -1;
                    }
                }
            }
        }

        // Drum-Trigger nach Sampleposition stabil sortieren. Swing kann dazu
        // fuehren, dass die Trigger beim Einsammeln nicht chronologisch stehen.
        // So muessen wir im Sample-Loop nicht mehr alle Events durchsuchen.
        for (int i = 1; i < synthTriggerCount; ++i)
        {
            const int offset = synthTriggerOffsets[(size_t)i];
            const int row = synthTriggerRows[(size_t)i];
            const float velocity = synthTriggerVelocities[(size_t)i];
            int j = i;
            while (j > 0 && synthTriggerOffsets[(size_t)(j - 1)] > offset)
            {
                synthTriggerOffsets[(size_t)j] = synthTriggerOffsets[(size_t)(j - 1)];
                synthTriggerRows[(size_t)j] = synthTriggerRows[(size_t)(j - 1)];
                synthTriggerVelocities[(size_t)j] = synthTriggerVelocities[(size_t)(j - 1)];
                --j;
            }
            synthTriggerOffsets[(size_t)j] = offset;
            synthTriggerRows[(size_t)j] = row;
            synthTriggerVelocities[(size_t)j] = velocity;
        }

        audioClock.store(blockEnd);

        const juce::ScopedLock lock(pluginLock);

        if (plugin)
        {
            // Ein geladenes Instrument erhält weiterhin die MIDI-Noten.
            plugin->processBlock(buffer, midi);

            const float masterGain = gain.load();
            for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
                buffer.applyGain(ch, 0, buffer.getNumSamples(), masterGain);
        }
        else
        {
            // Blockkonstanten vorab berechnen: teure Trigonometrie und
            // Effektparameter muessen nicht fuer jedes einzelne Sample neu entstehen.
            std::array<float, 4> driveAmount {};
            std::array<float, 4> driveNormalization {};
            std::array<float, 4> delayWetValues {};
            std::array<float, 4> reverbWetValues {};
            std::array<float, 4> leftPanGains {};
            std::array<float, 4> rightPanGains {};
            std::array<float, 4> channelGains {};
            for (int row = 0; row < 4; ++row)
            {
                const size_t index = (size_t)row;
                const float drive = channelDistortion[index].load();
                if (drive > 0.0001f)
                {
                    driveAmount[index] = 1.0f + drive * 19.0f;
                    driveNormalization[index] = 1.0f / std::tanh(driveAmount[index]);
                }
                delayWetValues[index] = channelDelayWet[index].load();
                reverbWetValues[index] = channelReverbWet[index].load();
                channelGains[index] = drumGain[index].load();
                const float pan = juce::jlimit(-1.0f, 1.0f, drumPan[index].load());
                const float angle = (pan + 1.0f) * juce::MathConstants<float>::pi * 0.25f;
                leftPanGains[index] = std::cos(angle);
                rightPanGains[index] = std::sin(angle);
            }

            // Master-Gain und Hüllkurven einmal pro Block lesen statt
            // wiederholt atomare Parameterzugriffe im Sample-Loop auszuführen.
            const float masterGain = gain.load();
            // Kanalzeiger und Kanalanzahl vor der Sample-Schleife erfassen.
            // Die Drum-Summe wird dadurch ohne addSample()-Aufrufe geschrieben.
            auto* drumOutputChannelData = buffer.getArrayOfWritePointers();
            const int drumOutputChannelCount = buffer.getNumChannels();
            const EnvelopeSnapshot envelopeSnapshot {
                envelopeValues[0].load(), envelopeValues[1].load(),
                envelopeValues[2].load(), envelopeValues[3].load()
            };

            // Interne Drum-Engine: MintStudio klingt auch ohne VST3.
            int synthTriggerIndex = 0;
            for (int sample = 0; sample < info.numSamples; ++sample)
            {
                while (synthTriggerIndex < synthTriggerCount
                       && synthTriggerOffsets[(size_t)synthTriggerIndex] == sample)
                {
                    triggerDrum(synthTriggerRows[(size_t)synthTriggerIndex],
                                synthTriggerVelocities[(size_t)synthTriggerIndex]);
                    ++synthTriggerIndex;
                }

                float leftMix = 0.0f;
                float rightMix = 0.0f;
                for (int row = 0; row < 4; ++row)
                {
                    // Stimmen laufen auch bei Mute/Solo weiter, bleiben aber stumm.
                    const float rendered = renderDrumSample(row, &envelopeSnapshot);
                    const size_t index = (size_t)row;
                    float value = rendered * channelGains[index];
                    if (driveAmount[index] > 0.0f)
                        value = std::tanh(value * driveAmount[index])
                              * driveNormalization[index];

                    auto& delayBuffer = delayBuffers[(size_t)row];
                    int delayWrite = delayWritePositions[(size_t)row];
                    const int delayRead = (delayWrite + (int)delayBuffer.size() - delayLengthSamples[index])
                                          % (int)delayBuffer.size();
                    const float delayed = delayBuffer[(size_t)delayRead];
                    delayBuffer[(size_t)delayWrite] = value + delayed * 0.28f;
                    delayWritePositions[(size_t)row] = (delayWrite + 1) % (int)delayBuffer.size();
                    const float delayWet = delayWetValues[index];
                    value = value * (1.0f - delayWet) + delayed * delayWet;

                    auto& reverbBuffer = reverbBuffers[(size_t)row];
                    int reverbWrite = reverbWritePositions[(size_t)row];
                    const int reverbRead = (reverbWrite + (int)reverbBuffer.size() - reverbLengthSamples[index])
                                           % (int)reverbBuffer.size();
                    const float reverberated = reverbBuffer[(size_t)reverbRead];
                    reverbBuffer[(size_t)reverbWrite] = value + reverberated * 0.66f;
                    reverbWritePositions[(size_t)row] = (reverbWrite + 1) % (int)reverbBuffer.size();
                    const float reverbWet = reverbWetValues[index];
                    value = value * (1.0f - reverbWet) + reverberated * reverbWet;

                    if (!audibleChannels[(size_t)row])
                        continue;
                    leftMix += value * leftPanGains[index];
                    rightMix += value * rightPanGains[index];
                }

                if (drumOutputChannelCount == 1)
                    drumOutputChannelData[0][sample] += (leftMix + rightMix)
                                                          * 0.70710678f * masterGain;
                else if (drumOutputChannelCount >= 2)
                {
                    drumOutputChannelData[0][sample] += leftMix * masterGain;
                    drumOutputChannelData[1][sample] += rightMix * masterGain;
                    for (int ch = 2; ch < drumOutputChannelCount; ++ch)
                        drumOutputChannelData[ch][sample] +=
                            (leftMix + rightMix) * 0.5f * masterGain;
                }
            }
        }

        // Metronom wird nach Instrument/Drum-Engine zugemischt und bleibt damit
        // auch bei geladenem VST3 hörbar. Die Klick-Stimme läuft blockübergreifend.
        // Den Pegel einmal pro Audioblock lesen, nicht bei jedem neu gestarteten Klick.
        const float metronomeLevelForBlock = metronomeLevel.load();
        if (metronomeEnabledForBlock || metronomeVoiceRemaining > 0)
        {
            // Kanalzeiger einmal pro Block holen und den Klick direkt addieren.
            // So entfallen wiederholte addSample()-Zugriffe im inneren Sample-Loop.
            auto* metronomeChannelData = buffer.getArrayOfWritePointers();
            const int metronomeChannelCount = buffer.getNumChannels();
            int triggerIndex = 0;
            const int clickLength = juce::jmax(1, (int)(sampleRate * 0.035));
            for (int sample = 0; sample < info.numSamples; ++sample)
            {
                while (triggerIndex < metronomeTriggerCount
                       && metronomeTriggerOffsets[(size_t)triggerIndex] == sample)
                {
                    metronomeVoiceRemaining = clickLength;
                    metronomeVoicePhase = 0.0;
                    metronomeVoiceFrequency = metronomeAccents[(size_t)triggerIndex]
                        ? 2400.0 : 1800.0;
                    metronomeVoiceAmplitude = (metronomeAccents[(size_t)triggerIndex]
                        ? 0.22f : 0.14f) * metronomeLevelForBlock;
                    ++triggerIndex;
                }

                if (metronomeVoiceRemaining > 0 && sampleRate > 0.0)
                {
                    const float envelope = (float)metronomeVoiceRemaining / (float)clickLength;
                    const float click = (float)std::sin(metronomeVoicePhase)
                                      * envelope * metronomeVoiceAmplitude;
                    metronomeVoicePhase += juce::MathConstants<double>::twoPi
                                         * metronomeVoiceFrequency / sampleRate;
                    --metronomeVoiceRemaining;
                    for (int channel = 0; channel < metronomeChannelCount; ++channel)
                        metronomeChannelData[channel][sample] += click;
                }
            }
        }

        // Master-Automation wird auf den kompletten Mix angewendet, einschließlich Metronom und VST3.
        if (playingForBlock)
        {
            const float samplesPerStep = (float)(sampleRate * 60.0 / bpmForBlock / 4.0);
            if (samplesPerStep > 0.0f)
            {
                const float stepBase = (float)playheadStep.load();
                const float targetRate = masterAutomationRate.load();
                // Interpolationsmodus einmal pro Block erfassen, nicht pro Sample atomar laden.
                const bool smoothAutomationForBlock = masterAutomation.isSmoothInterpolation();
                // Kurze Glättung verhindert hörbare Sprünge beim Ändern der Rate.
                const float rateSmoothing = sampleRate > 0.0
                    ? std::exp(-1.0f / (float)(sampleRate * 0.020)) : 0.0f;
                // Kanalzeiger einmal holen: im Sample-Loop direkt auf die
                // Audiodaten zugreifen statt getSample/setSample aufzurufen.
                auto* automationChannelData = buffer.getArrayOfWritePointers();
                const int automationChannelCount = buffer.getNumChannels();
                const int automationSampleCount = buffer.getNumSamples();
                for (int sample = 0; sample < automationSampleCount; ++sample)
                {
                    automationRateSmoothed = targetRate
                        + rateSmoothing * (automationRateSmoothed - targetRate);
                    const float position = std::fmod(
                        (stepBase + (float)sample / samplesPerStep) * automationRateSmoothed, 16.0f);
                    const float automationGain = masterAutomation.getGainAtPosition(position, smoothAutomationForBlock);
                    for (int channel = 0; channel < automationChannelCount; ++channel)
                        automationChannelData[channel][sample] *= automationGain;
                }
            }
        }

        // Master-Limiter liegt hinter interner Engine und VST3-Ausgang.
        if (masterLimiterEnabled.load())
        {
            const float ceiling = juce::jlimit(0.10f, 1.0f, masterLimiterCeiling.load());
            for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
            {
                auto* data = buffer.getWritePointer(channel);
                for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
                    data[sample] = ceiling * std::tanh(data[sample] / ceiling);
            }
        }

        // Den finalen Master-Ausgang nach Instrumenten, Metronom und Limiter aufnehmen.
        if (recordingActive.load())
        {
            const juce::ScopedLock recordingGuard(recordingLock);
            if (recordingWriter != nullptr)
                recordingWriter->write(buffer.getArrayOfReadPointers(), buffer.getNumSamples());
        }

        // Ausgangspegel erfassen; die GUI liest den Spitzenwert atomar aus.
        float peakLeft = 0.0f;
        float peakRight = 0.0f;
        const int meterChannelCount = buffer.getNumChannels();
        const int meterSampleCount = buffer.getNumSamples();
        const auto* const* meterChannelData = buffer.getArrayOfReadPointers();
        if (meterChannelCount > 0)
        {
            if (meterChannelCount > 1)
            {
                // Beide Spitzenwerte in einem Durchlauf über den Audioblock erfassen.
                const float* const leftData = meterChannelData[0];
                const float* const rightData = meterChannelData[1];
                for (int i = 0; i < meterSampleCount; ++i)
                {
                    peakLeft = juce::jmax(peakLeft, std::abs(leftData[i]));
                    peakRight = juce::jmax(peakRight, std::abs(rightData[i]));
                }
            }
            else
            {
                const float* const monoData = meterChannelData[0];
                for (int i = 0; i < meterSampleCount; ++i)
                    peakLeft = juce::jmax(peakLeft, std::abs(monoData[i]));
            }
        }
        peakMeterLeft.store(juce::jmax(peakMeterLeft.load(), peakLeft));
        peakMeterRight.store(juce::jmax(peakMeterRight.load(), peakRight));
    }

    void captureSlotSoundState(int slot)
    {
        if (slot < 0 || slot >= 8) return;
        auto& state = arrangerSoundStates[(size_t)slot];
        for (int row = 0; row < 4; ++row)
        {
            const auto i = (size_t)row;
            state.volumes[i] = drumGain[i].load();
            state.pans[i] = drumPan[i].load();
            state.mutes[i] = channelMute[i].load();
            state.solos[i] = channelSolo[i].load();
            state.distortion[i] = channelDistortion[i].load();
            state.delayWet[i] = channelDelayWet[i].load();
            state.reverbWet[i] = channelReverbWet[i].load();
            state.sampleFiles[i] = samplePaths[i];
            state.pitch[i] = (float)pitchSliders[row].getValue();
            state.starts[i] = sampleStart[i].load();
            state.ends[i] = sampleEnd[i].load();
            state.reverse[i] = reverseSample[i].load();
            state.choke[i] = chokeGroup[i].load();
            state.fadeIn[i] = sampleFadeIn[i].load();
            state.fadeOut[i] = sampleFadeOut[i].load();
        }
        for (int i = 0; i < 4; ++i)
            state.envelope[(size_t)i] = envelopeValues[(size_t)i].load();
        state.masterGain = gain.load();
        state.limiterEnabled = masterLimiterEnabled.load();
        state.limiterCeiling = masterLimiterCeiling.load();
        state.valid = true;
    }

    private: struct SlotSoundState; public:
    juce::var createSlotSoundObject(const SlotSoundState& state)
    {
        juce::DynamicObject::Ptr obj = new juce::DynamicObject();
        auto addFloats = [&obj](const char* name, const auto& values)
        {
            juce::Array<juce::var> a;
            for (const auto& v : values) a.add((double)v);
            obj->setProperty(name, a);
        };
        auto addBools = [&obj](const char* name, const auto& values)
        {
            juce::Array<juce::var> a;
            for (const auto& v : values) a.add((bool)v);
            obj->setProperty(name, a);
        };
        addFloats("volumes", state.volumes); addFloats("pans", state.pans);
        addBools("mutes", state.mutes); addBools("solos", state.solos);
        addFloats("distortion", state.distortion); addFloats("delayWet", state.delayWet);
        addFloats("reverbWet", state.reverbWet); addFloats("pitch", state.pitch);
        addFloats("starts", state.starts); addFloats("ends", state.ends);
        addBools("reverse", state.reverse); addFloats("choke", state.choke);
        addFloats("fadeIn", state.fadeIn); addFloats("fadeOut", state.fadeOut);
        addFloats("envelope", state.envelope);
        juce::Array<juce::var> files;
        for (const auto& path : state.sampleFiles) files.add(path);
        obj->setProperty("sampleFiles", files);
        obj->setProperty("masterGain", state.masterGain);
        obj->setProperty("limiterEnabled", state.limiterEnabled);
        obj->setProperty("limiterCeiling", state.limiterCeiling);
        obj->setProperty("valid", state.valid);
        return juce::var(obj.get());
    }

    void readSlotSoundObject(int slot, const juce::var& value)
    {
        if (slot < 0 || slot >= 8 || !value.isObject()) return;
        auto* obj = value.getDynamicObject();
        auto& state = arrangerSoundStates[(size_t)slot];
        auto readFloats = [obj](const char* name, auto& dest)
        {
            const auto v = obj->getProperty(name);
            if (v.isArray() && v.getArray()->size() == (int)dest.size())
                for (int i = 0; i < (int)dest.size(); ++i)
                    dest[(size_t)i] = (float)(double)v.getArray()->getReference(i);
        };
        auto readBools = [obj](const char* name, auto& dest)
        {
            const auto v = obj->getProperty(name);
            if (v.isArray() && v.getArray()->size() == (int)dest.size())
                for (int i = 0; i < (int)dest.size(); ++i)
                    dest[(size_t)i] = (bool)v.getArray()->getReference(i);
        };
        readFloats("volumes", state.volumes); readFloats("pans", state.pans);
        readBools("mutes", state.mutes); readBools("solos", state.solos);
        readFloats("distortion", state.distortion); readFloats("delayWet", state.delayWet);
        readFloats("reverbWet", state.reverbWet); readFloats("pitch", state.pitch);
        readFloats("starts", state.starts); readFloats("ends", state.ends);
        readBools("reverse", state.reverse); readFloats("choke", state.choke);
        readFloats("fadeIn", state.fadeIn); readFloats("fadeOut", state.fadeOut);
        readFloats("envelope", state.envelope);
        const auto files = obj->getProperty("sampleFiles");
        if (files.isArray() && files.getArray()->size() == 4)
            for (int i = 0; i < 4; ++i) state.sampleFiles[(size_t)i] = files.getArray()->getReference(i).toString();
        state.masterGain = juce::jlimit(0.0f, 1.0f, (float)(double)obj->getProperty("masterGain"));
        state.limiterEnabled = (bool)obj->getProperty("limiterEnabled");
        state.limiterCeiling = juce::jlimit(0.1f, 1.0f, (float)(double)obj->getProperty("limiterCeiling"));
        state.valid = (bool)obj->getProperty("valid");
    }

    void applySlotSoundState(int slot)
    {
        if (slot < 0 || slot >= 8) return;
        const auto& state = arrangerSoundStates[(size_t)slot];
        if (!state.valid) return; // Alte Song-Dateien behalten den bisherigen globalen Klangzustand.
        bool missingSample = false;
        for (int row = 0; row < 4; ++row)
        {
            const auto i = (size_t)row;
            drumGain[i].store(juce::jlimit(0.0f, 1.0f, state.volumes[i]));
            channelVolumes[row].setValue(state.volumes[i], juce::dontSendNotification);
            drumPan[i].store(juce::jlimit(-1.0f, 1.0f, state.pans[i]));
            panSliders[row].setValue(state.pans[i], juce::dontSendNotification);
            channelMute[i].store(state.mutes[i]); muteButtons[row].setToggleState(state.mutes[i], juce::dontSendNotification);
            channelSolo[i].store(state.solos[i]); soloButtons[row].setToggleState(state.solos[i], juce::dontSendNotification);
            channelDistortion[i].store(juce::jlimit(0.0f, 1.0f, state.distortion[i]));
            channelDelayWet[i].store(juce::jlimit(0.0f, 1.0f, state.delayWet[i]));
            channelReverbWet[i].store(juce::jlimit(0.0f, 1.0f, state.reverbWet[i]));
            pitchSliders[row].setValue(juce::jlimit(-24.0f, 24.0f, state.pitch[i]), juce::sendNotificationSync);
            const float start = juce::jlimit(0.0f, 0.95f, state.starts[i]);
            const float end = juce::jlimit(start + 0.0001f, 1.0f, state.ends[i]);
            sampleStart[i].store(start); sampleEnd[i].store(end);
            startSliders[row].setValue(start, juce::dontSendNotification); endSliders[row].setValue(end, juce::dontSendNotification);
            reverseSample[i].store(state.reverse[i]); reverseButtons[row].setToggleState(state.reverse[i], juce::dontSendNotification);
            chokeGroup[i].store(juce::jlimit(0, 4, state.choke[i])); chokeGroups[row].setSelectedId(chokeGroup[i].load() + 1, juce::dontSendNotification);
            sampleFadeIn[i].store(juce::jlimit(0.0f, 1.0f, state.fadeIn[i]));
            sampleFadeOut[i].store(juce::jlimit(0.0f, 2.0f, state.fadeOut[i]));
            if (state.sampleFiles[i].isNotEmpty())
            {
                const juce::File f(state.sampleFiles[i]);
                if (!f.existsAsFile() || !loadDrumSampleFromFile(row, f, false))
                { samplePointers[i].store(nullptr); samplePaths[i].clear(); missingSample = true; }
            }
            else { samplePointers[i].store(nullptr); samplePaths[i].clear(); }
        }
        for (int i = 0; i < 4; ++i)
        {
            const float lo = i == 2 ? 0.0f : 0.001f, hi = i == 2 ? 1.0f : 2.0f;
            const float v = juce::jlimit(lo, hi, state.envelope[(size_t)i]);
            envelopeValues[(size_t)i].store(v); envelopeSliders[i].setValue(v, juce::dontSendNotification);
        }
        gain.store(state.masterGain); volume.setValue(state.masterGain, juce::dontSendNotification);
        masterLimiterEnabled.store(state.limiterEnabled); limiterButton.setToggleState(state.limiterEnabled, juce::dontSendNotification);
        masterLimiterCeiling.store(state.limiterCeiling); limiterSlider.setValue(state.limiterCeiling, juce::dontSendNotification);
        const int selected = juce::jlimit(0, 3, sampleSelect.getSelectedId() - 1);
        fadeInSlider.setValue(sampleFadeIn[(size_t)selected].load(), juce::dontSendNotification);
        fadeOutSlider.setValue(sampleFadeOut[(size_t)selected].load(), juce::dontSendNotification);
        fxSliders[0].setValue(channelDistortion[(size_t)selected].load(), juce::dontSendNotification);
        fxSliders[1].setValue(channelDelayWet[(size_t)selected].load(), juce::dontSendNotification);
        fxSliders[2].setValue(channelReverbWet[(size_t)selected].load(), juce::dontSendNotification);
        if (missingSample) status.setText("Slot geladen; Sample-Datei nicht gefunden", juce::dontSendNotification);
        repaint();
    }

    void loadArrangerSlotIntoSteps(int slot)
    {
        if (slot < 0 || slot >= 8 || !arrangerSlotStored[(size_t)slot].load())
            return;
        for (int row = 0; row < 4; ++row)
            for (int step = 0; step < 16; ++step)
                steps[row][step].store(
                    arrangerPatterns[(size_t)slot][(size_t)row][(size_t)step].load());
        bpm.store(arrangerBpms[(size_t)slot].load());
        swing.store(arrangerSwings[(size_t)slot].load());
        arrangerPosition.store(slot);
        playheadStep.store(0);
    }

    void clearArrangerSlot(int slot)
    {
        if (slot < 0 || slot >= 8)
            return;

        recordArrangerUndoState();
        const auto si = (size_t)slot;
        arrangerSlotStored[si].store(false);
        arrangerBpms[si].store(140.0);
        arrangerSwings[si].store(0.0f);
        arrangerSoundStates[si] = SlotSoundState{};
        for (int row = 0; row < 4; ++row)
            for (int step = 0; step < 16; ++step)
                arrangerPatterns[si][(size_t)row][(size_t)step].store(false);

        arrangerSlotButtons[slot].setButtonText("STORE " + juce::String(slot + 1));
        arrangerHistoryActive = true;
        status.setText("Song-Slot " + juce::String(slot + 1)
                           + " geleert – Ctrl+Z stellt ihn wieder her",
                       juce::dontSendNotification);
        repaint();
    }

    void duplicateArrangerSlot(int sourceSlot)
    {
        if (sourceSlot < 0 || sourceSlot >= 8
            || !arrangerSlotStored[(size_t)sourceSlot].load())
        {
            status.setText("Leerer Slot kann nicht dupliziert werden",
                           juce::dontSendNotification);
            return;
        }

        int destinationSlot = -1;
        for (int offset = 1; offset < 8; ++offset)
        {
            const int candidate = (sourceSlot + offset) % 8;
            if (!arrangerSlotStored[(size_t)candidate].load())
            {
                destinationSlot = candidate;
                break;
            }
        }

        if (destinationSlot < 0)
        {
            status.setText("Alle Song-Slots sind belegt – zuerst einen Slot leeren",
                           juce::dontSendNotification);
            return;
        }

        // Snapshot vor dem Kopieren: ein einziger Undo-Schritt stellt den
        // vollständigen vorherigen Zustand aller acht Slots wieder her.
        recordArrangerUndoState();
        const auto source = (size_t)sourceSlot;
        const auto destination = (size_t)destinationSlot;
        for (int row = 0; row < 4; ++row)
            for (int step = 0; step < 16; ++step)
                arrangerPatterns[destination][(size_t)row][(size_t)step].store(
                    arrangerPatterns[source][(size_t)row][(size_t)step].load());

        arrangerBpms[destination].store(arrangerBpms[source].load());
        arrangerSwings[destination].store(arrangerSwings[source].load());
        arrangerSoundStates[destination] = arrangerSoundStates[source];
        arrangerSlotStored[destination].store(true);
        arrangerSlotButtons[destination].setButtonText(
            "SLOT " + juce::String(destinationSlot + 1) + " ✓");
        arrangerHistoryActive = true;
        status.setText("Slot " + juce::String(sourceSlot + 1) + " nach Slot "
                           + juce::String(destinationSlot + 1)
                           + " dupliziert – Ctrl+Z macht den Vorgang rückgängig",
                       juce::dontSendNotification);
        repaint();
    }

    void moveArrangerSlot(int slot, int direction)
    {
        const int destinationSlot = slot + direction;
        if (slot < 0 || slot >= 8 || destinationSlot < 0 || destinationSlot >= 8)
            return;
        if (!arrangerSlotStored[(size_t)slot].load())
        {
            status.setText("Leerer Slot kann nicht verschoben werden", juce::dontSendNotification);
            return;
        }

        recordArrangerUndoState();
        const auto a = (size_t)slot;
        const auto b = (size_t)destinationSlot;
        for (int row = 0; row < 4; ++row)
        {
            for (int step = 0; step < 16; ++step)
            {
                const bool valueA = arrangerPatterns[a][(size_t)row][(size_t)step].load();
                const bool valueB = arrangerPatterns[b][(size_t)row][(size_t)step].load();
                arrangerPatterns[a][(size_t)row][(size_t)step].store(valueB);
                arrangerPatterns[b][(size_t)row][(size_t)step].store(valueA);
            }
        }
        const bool storedA = arrangerSlotStored[a].load();
        const bool storedB = arrangerSlotStored[b].load();
        arrangerSlotStored[a].store(storedB);
        arrangerSlotStored[b].store(storedA);
        const double bpmA = arrangerBpms[a].load();
        const double bpmB = arrangerBpms[b].load();
        arrangerBpms[a].store(bpmB);
        arrangerBpms[b].store(bpmA);
        const float swingA = arrangerSwings[a].load();
        const float swingB = arrangerSwings[b].load();
        arrangerSwings[a].store(swingB);
        arrangerSwings[b].store(swingA);
        std::swap(arrangerSoundStates[a], arrangerSoundStates[b]);

        arrangerSlotButtons[slot].setButtonText(storedB
            ? "SLOT " + juce::String(slot + 1) + " ✓"
            : "STORE " + juce::String(slot + 1));
        arrangerSlotButtons[destinationSlot].setButtonText(storedA
            ? "SLOT " + juce::String(destinationSlot + 1) + " ✓"
            : "STORE " + juce::String(destinationSlot + 1));
        arrangerHistoryActive = true;
        status.setText("Song-Slot " + juce::String(slot + 1) + " und "
            + juce::String(destinationSlot + 1) + " in der Reihenfolge getauscht",
            juce::dontSendNotification);
        repaint();
    }

    void recallArrangerSlot(int slot)
    {
        if (slot < 0 || slot >= 8 || !arrangerSlotStored[(size_t)slot].load())
        {
            status.setText("Slot " + juce::String(slot + 1) + " ist leer",
                           juce::dontSendNotification);
            return;
        }

        // Das manuelle Laden beendet eine laufende Song-Wiedergabe bewusst.
        arrangerEnabled.store(false);
        playing.store(false);
        loadArrangerSlotIntoSteps(slot);
        applySlotSoundState(slot);
        bpmSlider.setValue(bpm.load(), juce::dontSendNotification);
        swingSlider.setValue(swing.load(), juce::dontSendNotification);
        resetSequence.store(true);
        status.setText("Slot " + juce::String(slot + 1) + " in den Sequencer geladen",
                       juce::dontSendNotification);
    }

    // Überträgt Mute/Solo-Änderungen unmittelbar in die atomaren Laufzeitdaten.
    // Der Audio-Callback liest ausschließlich diese atomaren Flags und greift
    // niemals direkt auf die GUI-Komponente zu.
    void refreshPlaylistRuntimeLaneStates()
    {
        bool anyLaneSolo = false;
        for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
            anyLaneSolo = anyLaneSolo || playlistGrid.isLaneSolo(track);

        const auto& clips = playlistGrid.getClips();
        for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
        {
            playlistRuntimeLaneProgram[(size_t)track].store(
                playlistGrid.getLanePrograms()[(size_t)track]);
            playlistRuntimeLanePan[(size_t)track].store(
                playlistGrid.getLanePans()[(size_t)track]);
            playlistRuntimeLaneTranspose[(size_t)track].store(
                playlistGrid.getLaneTransposes()[(size_t)track]);
            playlistRuntimeLaneMidiChannel[(size_t)track].store(
                playlistGrid.getLaneMidiChannels()[(size_t)track]);
            const bool laneAudible = !playlistGrid.isLaneMuted(track)
                && (!anyLaneSolo || playlistGrid.isLaneSolo(track));
            const bool wasLaneAudible =
                playlistRuntimeLaneAudible[(size_t)track].exchange(laneAudible);
            if (wasLaneAudible && !laneAudible)
                playlistRuntimeLaneStopRequested[(size_t)track].store(true);
            for (int bar = 0; bar < PlaylistGridComponent::barCount; ++bar)
            {
                const bool active = clips[(size_t)track][(size_t)bar]
                    && arrangerSlotStored[(size_t)track].load()
                    && laneAudible;
                playlistRuntimeClips[(size_t)track][(size_t)bar].store(active);
            }
        }
    }

    // Mischt alle am aktuellen Playlist-Takt aktiven Pattern-Slots in einen
    // gemeinsamen Step-Sequencer. So können mehrere Playlist-Lanes gleichzeitig
    // feuern; sie teilen sich derzeit noch das globale Kit und Tempo des ersten Slots.
    int loadPlaylistBarIntoSteps(int bar)
    {
        std::array<std::array<bool, 16>, 4> merged {};
        std::array<std::array<float, 16>, 4> mergedVelocity {};
        int firstTrack = -1;
        for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
        {
            if (!playlistRuntimeClips[(size_t)track][(size_t)bar].load())
                continue;
            if (firstTrack < 0)
                firstTrack = track;
            for (int row = 0; row < 4; ++row)
                for (int step = 0; step < 16; ++step)
                {
                    const bool active = arrangerPatterns[(size_t)track][(size_t)row][(size_t)step].load();
                    merged[(size_t)row][(size_t)step] = merged[(size_t)row][(size_t)step] || active;
                    if (active)
                        // Jeder aktive Lane-Beitrag erhöht die gemeinsame Anschlagsstärke.
                        // So wirkt der Pegel mehrerer gleichzeitig aktiver Lanes tatsächlich
                        // zusammen, statt dass nur der lauteste Slot gewinnt.
                        mergedVelocity[(size_t)row][(size_t)step] +=
                            0.80f * playlistRuntimeLaneGain[(size_t)track].load();
                }
        }

        if (firstTrack < 0)
        {
            for (int row = 0; row < 4; ++row)
                for (int step = 0; step < 16; ++step)
                    steps[(size_t)row][(size_t)step].store(false);
            playlistSilenceBar.store(true);
            return -1;
        }

        for (int row = 0; row < 4; ++row)
            for (int step = 0; step < 16; ++step)
            {
                steps[(size_t)row][(size_t)step].store(merged[(size_t)row][(size_t)step]);
                stepVelocities[(size_t)row][(size_t)step].store(
                    merged[(size_t)row][(size_t)step]
                        ? juce::jlimit(0.01f, 1.0f, mergedVelocity[(size_t)row][(size_t)step])
                        : 0.80f);
            }
        bpm.store(arrangerBpms[(size_t)firstTrack].load());
        swing.store(arrangerSwings[(size_t)firstTrack].load());
        arrangerPosition.store(firstTrack);
        playheadStep.store(0);
        playlistSilenceBar.store(false);
        return firstTrack;
    }

    void startArrangerPlayback(int startSlot, bool singleSlot)
    {
        if (startSlot < 0 || startSlot >= 8 || !arrangerSlotStored[(size_t)startSlot].load())
        {
            status.setText("Dieser Song-Slot ist leer", juce::dontSendNotification);
            return;
        }

        playlistPlayback.store(false);
        arrangerSingleSlotPlayback.store(singleSlot);
        loadArrangerSlotIntoSteps(startSlot);
        applySlotSoundState(startSlot);
        arrangerEnabled.store(true);
        resetSequence.store(true);
        playing.store(true);
        status.setText(singleSlot
            ? "Spiele nur Song-Slot " + juce::String(startSlot + 1)
            : "Song startet ab Slot " + juce::String(startSlot + 1),
            juce::dontSendNotification);
    }

    void startArrangerSlot(int slot)
    {
        startArrangerPlayback(slot, true);
    }

    void startArranger()
    {
        // Eine zuvor mit LOAD ausgewählte Position bleibt der Song-Einstieg.
        int startSlot = arrangerPosition.load();
        if (startSlot < 0 || startSlot >= 8
            || !arrangerSlotStored[(size_t)startSlot].load())
        {
            startSlot = -1;
            for (int slot = 0; slot < 8; ++slot)
                if (arrangerSlotStored[(size_t)slot].load())
                { startSlot = slot; break; }
        }

        if (startSlot < 0)
        {
            status.setText("Arranger ist leer – zuerst Patterns in Slots speichern",
                           juce::dontSendNotification);
            return;
        }
        // Wenn Playlist-Clips vorhanden sind, wird die Playlist als zeitliche
        // Abfolge verwendet. Die GUI-Daten werden vor dem Start in atomare
        // Laufzeitdaten kopiert; der Audio-Callback liest keine GUI-Arrays.
        refreshPlaylistRuntimeLaneStates();
        bool hasPlaylistClips = false;
        for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
        {
            playlistRuntimeLaneGain[(size_t)track].store(playlistGrid.getLaneGains()[(size_t)track]);
            for (int bar = 0; bar < PlaylistGridComponent::barCount; ++bar)
                hasPlaylistClips = hasPlaylistClips
                    || playlistRuntimeClips[(size_t)track][(size_t)bar].load();
        }

        if (hasPlaylistClips)
        {
            int startBar = 0;
            int startTrack = -1;
            for (int bar = 0; bar < PlaylistGridComponent::barCount && startTrack < 0; ++bar)
                for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                    if (playlistRuntimeClips[(size_t)track][(size_t)bar].load())
                    { startBar = bar; startTrack = track; break; }
            if (startTrack >= 0)
            {
                playlistPlaybackBar.store(startBar);
                playlistPlayback.store(true);
                arrangerSingleSlotPlayback.store(false);
                const int firstTrack = loadPlaylistBarIntoSteps(startBar);
                if (firstTrack >= 0)
                    applySlotSoundState(firstTrack);
                arrangerEnabled.store(true);
                resetSequence.store(true);
                playing.store(true);
                status.setText("Playlist startet bei Takt " + juce::String(startBar + 1)
                    + " – aktive Lanes werden gemeinsam abgespielt",
                    juce::dontSendNotification);
                return;
            }
        }

        startArrangerPlayback(startSlot, false);
    }

    void advanceArrangerAtBarBoundary()
    {
        if (!arrangerEnabled.load())
            return;

        if (playlistPlayback.load())
        {
            int nextBar = playlistPlaybackBar.load() + 1;
            if (nextBar >= PlaylistGridComponent::barCount)
            {
                if (!arrangerLoop.load())
                {
                    playlistPlayback.store(false);
                    arrangerEnabled.store(false);
                    playing.store(false);
                    return;
                }
                nextBar = 0;
            }

            playlistPlaybackBar.store(nextBar);
            const int firstTrack = loadPlaylistBarIntoSteps(nextBar);
            if (firstTrack >= 0)
                pendingSlotSoundApply.store(firstTrack);
            return;
        }

        if (arrangerSingleSlotPlayback.exchange(false))
        {
            arrangerEnabled.store(false);
            playing.store(false);
            return;
        }

        int next = arrangerPosition.load() + 1;
        for (int checked = 0; checked < 8; ++checked)
        {
            if (next >= 8)
            {
                if (!arrangerLoop.load())
                {
                    arrangerEnabled.store(false);
                    playing.store(false);
                    return;
                }
                next = 0;
            }

            if (arrangerSlotStored[(size_t)next].load())
            {
                loadArrangerSlotIntoSteps(next);
                pendingSlotSoundApply.store(next);
                return;
            }
            ++next;
        }

        arrangerEnabled.store(false);
        playing.store(false);
    }

    bool isChannelAudible(int row) const
    {
        if (row < 0 || row >= 4 || channelMute[(size_t)row].load())
            return false;
        bool anySolo = false;
        for (int i = 0; i < 4; ++i)
            anySolo = anySolo || channelSolo[(size_t)i].load();
        return !anySolo || channelSolo[(size_t)row].load();
    }

    void timerCallback() override
    {
        const bool playlistIsRunning = arrangerEnabled.load() && playing.load()
            && playlistPlayback.load();
        playlistGrid.setPlaybackPosition(playlistPlaybackBar.load(),
            arrangerPosition.load(), playlistIsRunning);

        if (arrangerEnabled.load() && playing.load())
        {
            if (playlistPlayback.load())
            {
                const int currentBar = juce::jlimit(0, PlaylistGridComponent::barCount - 1,
                    playlistPlaybackBar.load());
                int activeLaneCount = 0;
                for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                    if (playlistRuntimeClips[(size_t)track][(size_t)currentBar].load())
                        ++activeLaneCount;

                arrangerPlaybackLabel.setText(
                    "PLAYLIST: BAR " + juce::String(currentBar + 1)
                    + "  |  ACTIVE LANES " + juce::String(activeLaneCount)
                    + "  |  SLOT " + juce::String(arrangerPosition.load() + 1),
                    juce::dontSendNotification);
            }
            else
            {
                arrangerPlaybackLabel.setText(
                    "PLAYING: SLOT " + juce::String(arrangerPosition.load() + 1)
                    + (arrangerSingleSlotPlayback.load() ? "  |  SINGLE" : "  |  SONG"),
                    juce::dontSendNotification);
            }
            arrangerPlaybackLabel.setColour(juce::Label::textColourId,
                                            juce::Colour(0xff79dca5));
        }
        else
        {
            // Auch im Stillstand bleibt sichtbar, welcher Slot als Einstieg markiert ist.
            const int selectedSlot = arrangerPosition.load();
            const bool validSelection = selectedSlot >= 0 && selectedSlot < 8
                && arrangerSlotStored[(size_t)selectedSlot].load();
            arrangerPlaybackLabel.setText(validSelection
                ? "READY: SLOT " + juce::String(selectedSlot + 1) + "  |  PLAY SONG STARTS HERE"
                : "PLAYBACK: STOPPED  |  NO SLOT SELECTED",
                juce::dontSendNotification);
            arrangerPlaybackLabel.setColour(juce::Label::textColourId,
                                            juce::Colour(0xffaab7c5));
        }

        const int slotToApply = pendingSlotSoundApply.exchange(-1);
        if (slotToApply >= 0)
        {
            applySlotSoundState(slotToApply);
            bpmSlider.setValue(bpm.load(), juce::dontSendNotification);
            swingSlider.setValue(swing.load(), juce::dontSendNotification);
        }
        // GUI-Regler dem aktuell vom Arranger geladenen Pattern angleichen.
        bpmSlider.setValue(bpm.load(), juce::dontSendNotification);
        swingSlider.setValue(swing.load(), juce::dontSendNotification);

        // Peak-Hold mit sanftem Rücklauf für die Mixer-Anzeige.
        const float newLeft = peakMeterLeft.exchange(0.0f);
        const float newRight = peakMeterRight.exchange(0.0f);
        displayedPeakLeft.store(juce::jmax(newLeft, displayedPeakLeft.load() * 0.82f));
        displayedPeakRight.store(juce::jmax(newRight, displayedPeakRight.load() * 0.82f));
        repaint(25, 685, 560, 120);

        if (!playing.load())
        {
            stepPosition.setText("STEP: --", juce::dontSendNotification);
            const juce::Colour rowColours[] {
                juce::Colour(0xff43a77b), juce::Colour(0xff9470ca),
                juce::Colour(0xffc39443), juce::Colour(0xff548bc7)
            };
            for (int row = 0; row < 4; ++row)
                for (int col = 0; col < 16; ++col)
                {
                    stepButtons[row][col]->setColour(
                        juce::TextButton::buttonColourId,
                        juce::Colour(0xff343e4d));
                    stepButtons[row][col]->setColour(
                        juce::TextButton::buttonOnColourId, rowColours[row]);
                }
            return;
        }

        const int step = playheadStep.load();
        stepPosition.setText("STEP: " + juce::String(step + 1),
                             juce::dontSendNotification);
        const juce::Colour rowColours[] {
            juce::Colour(0xff43a77b), juce::Colour(0xff9470ca),
            juce::Colour(0xffc39443), juce::Colour(0xff548bc7)
        };
        for (int row = 0; row < 4; ++row)
        {
            for (int col = 0; col < 16; ++col)
            {
                const bool isCurrent = (col == step);
                stepButtons[row][col]->setColour(
                    juce::TextButton::buttonColourId,
                    isCurrent ? juce::Colour(0xffe6c65b)
                              : juce::Colour(0xff343e4d));
                stepButtons[row][col]->setColour(
                    juce::TextButton::buttonOnColourId,
                    isCurrent ? juce::Colour(0xffe6c65b) : rowColours[row]);
            }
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

        // Sample-Wellenform mit Start-/End-Markern
        const int wavePanelY = 555;
        const int wavePanelHeight = 115;
        const juce::Rectangle<float> waveBounds(40.0f, (float)(wavePanelY + 38),
                                                (float)getWidth() - 80.0f, 62.0f);
        g.setColour(juce::Colour(0xff202733));
        g.fillRoundedRectangle(25.0f, (float)wavePanelY,
                               (float)getWidth() - 50.0f,
                               (float)wavePanelHeight, 8.0f);
        g.setColour(green);
        g.setFont(juce::Font(17.0f, juce::Font::bold));
        g.drawText("SAMPLE WAVEFORM  |  START / END DRAGGEN",
                   40, wavePanelY + 7, 430, 25, juce::Justification::left);

        const int selectedRow = juce::jlimit(0, 3, sampleSelect.getSelectedId() - 1);
        const auto* sample = samplePointers[(size_t)selectedRow].load();
        g.setColour(juce::Colour(0xff394352));
        g.drawRoundedRectangle(waveBounds, 4.0f, 1.0f);
        if (sample != nullptr && sample->audio.getNumSamples() > 0)
        {
            const auto& audio = sample->audio;
            const int total = audio.getNumSamples();
            const float start = sampleStart[(size_t)selectedRow].load();
            const float finish = sampleEnd[(size_t)selectedRow].load();
            const float visibleStart = waveViewStart;
            const float visibleSpan = 1.0f / waveZoom;
            const float visibleEnd = juce::jmin(1.0f, visibleStart + visibleSpan);
            const int columns = juce::jmax(1, (int)waveBounds.getWidth());
            g.setColour(juce::Colour(0xff43a77b));
            for (int x = 0; x < columns; ++x)
            {
                const float t0 = visibleStart + ((float)x / (float)columns) * (visibleEnd - visibleStart);
                const float t1 = visibleStart + ((float)(x + 1) / (float)columns) * (visibleEnd - visibleStart);
                const int first = juce::jlimit(0, total - 1, (int)(t0 * (float)total));
                const int last = juce::jlimit(first + 1, total, (int)(t1 * (float)total));
                float peak = 0.0f;
                for (int n = first; n < last; ++n)
                    for (int ch = 0; ch < audio.getNumChannels(); ++ch)
                        peak = juce::jmax(peak, std::abs(audio.getSample(ch, n)));
                const float px = waveBounds.getX() + (float)x;
                const float half = peak * waveBounds.getHeight() * 0.46f;
                g.drawVerticalLine((int)px, waveBounds.getCentreY() - half,
                                   waveBounds.getCentreY() + half);
            }
            auto markerX = [&](float position)
            {
                return waveBounds.getX() + ((position - visibleStart) / (visibleEnd - visibleStart))
                       * waveBounds.getWidth();
            };
            if (start >= visibleStart && start <= visibleEnd)
            {
                const float sx = markerX(start);
                g.setColour(juce::Colour(0xffe6c65b));
                g.drawVerticalLine((int)sx, waveBounds.getY(), waveBounds.getBottom());
                g.setColour(juce::Colours::white);
                g.setFont(11.0f);
                g.drawText("START", (int)sx + 3, (int)waveBounds.getY(), 48, 14, juce::Justification::left);
            }
            if (finish >= visibleStart && finish <= visibleEnd)
            {
                const float ex = markerX(finish);
                g.setColour(juce::Colour(0xffe07878));
                g.drawVerticalLine((int)ex, waveBounds.getY(), waveBounds.getBottom());
                g.setColour(juce::Colours::white);
                g.setFont(11.0f);
                g.drawText("END", (int)ex - 36, (int)waveBounds.getY(), 34, 14, juce::Justification::right);
            }
            g.setColour(juce::Colours::lightgrey);
            g.setFont(11.0f);
            g.drawText("ZOOM " + juce::String(waveZoom, 1) + "x  |  SHIFT+SCROLL: PAN  |  ←/→: FEIN", 
                       waveBounds.toNearestInt().withY((int)waveBounds.getBottom() - 13).withHeight(13),
                       juce::Justification::centredRight);
        }
        else
        {
            g.setColour(juce::Colours::lightgrey);
            g.setFont(13.0f);
            g.drawText("Noch kein Sample geladen – WAV im Channel Rack laden.",
                       waveBounds.toNearestInt(), juce::Justification::centred);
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

        // Master-Stereometer: Balken zeigen den zuletzt gemessenen Peak.
        g.setColour(panel);
        g.fillRoundedRectangle(45.0f, (float)(mixerY + 38), 112.0f, 70.0f, 5.0f);
        g.setColour(juce::Colours::white);
        g.setFont(11.0f);
        g.drawText("MASTER L / R", 49, mixerY + 40, 104, 14, juce::Justification::centred);
        const float meterL = juce::jlimit(0.0f, 1.0f, displayedPeakLeft.load());
        const float meterR = juce::jlimit(0.0f, 1.0f, displayedPeakRight.load());
        g.setColour(juce::Colour(0xff394352));
        g.fillRoundedRectangle(57.0f, (float)(mixerY + 60), 88.0f, 9.0f, 3.0f);
        g.fillRoundedRectangle(57.0f, (float)(mixerY + 78), 88.0f, 9.0f, 3.0f);
        g.setColour(meterL > 0.95f || meterR > 0.95f ? juce::Colour(0xffe07878) : green);
        g.fillRoundedRectangle(57.0f, (float)(mixerY + 60), 88.0f * meterL, 9.0f, 3.0f);
        g.fillRoundedRectangle(57.0f, (float)(mixerY + 78), 88.0f * meterR, 9.0f, 3.0f);
        g.setColour(juce::Colours::lightgrey);
        g.setFont(9.0f);
        g.drawText("L", 47, mixerY + 58, 9, 12, juce::Justification::centred);
        g.drawText("R", 47, mixerY + 76, 9, 12, juce::Justification::centred);

        const juce::String channels[] = { "KICK", "CLAP", "HI-HAT", "SNARE" };
        for (int i = 0; i < 4; ++i)
        {
            const int x = 175 + i * 105;
            g.setColour(panel);
            g.fillRoundedRectangle((float)x, (float)(mixerY + 38), 85.0f, 70.0f, 5.0f);
            g.setColour(juce::Colours::white);
            g.setFont(11.0f);
            g.drawText(channels[i], x, mixerY + 42, 85, 16, juce::Justification::centred);
            g.setColour(channelMute[(size_t)i].load() ? juce::Colour(0xffe07878) : juce::Colour(0xff394352));
            g.fillRoundedRectangle((float)(x + 13), (float)(mixerY + 65), 25.0f, 18.0f, 3.0f);
            g.setColour(channelSolo[(size_t)i].load() ? juce::Colour(0xffe6c65b) : juce::Colour(0xff394352));
            g.fillRoundedRectangle((float)(x + 47), (float)(mixerY + 65), 25.0f, 18.0f, 3.0f);
            g.setColour(juce::Colours::white);
            g.setFont(10.0f);
            g.drawText("M", x + 13, mixerY + 66, 25, 16, juce::Justification::centred);
            g.drawText("S", x + 47, mixerY + 66, 25, 16, juce::Justification::centred);
            g.setColour(juce::Colours::lightgrey);
            g.setFont(9.0f);
            g.drawText("MUTE", x + 8, mixerY + 86, 35, 12, juce::Justification::centred);
            g.drawText("SOLO", x + 43, mixerY + 86, 35, 12, juce::Justification::centred);
        }

        g.setColour(juce::Colour(0xff202733));
        g.fillRoundedRectangle(25.0f, 820.0f, (float)getWidth() - 50.0f, 115.0f, 8.0f);

        g.setColour(juce::Colour(0xff202733));
        g.fillRoundedRectangle(25.0f, 1035.0f, (float)getWidth() - 50.0f, 100.0f, 8.0f);
        g.setColour(green);
        g.setFont(juce::Font(12.0f, juce::Font::bold));
        g.drawText("MASTER OUTPUT PROTECTION", 40, 895, 260, 18, juce::Justification::left);
    }

    void mouseDown(const juce::MouseEvent& event) override
    {
        grabKeyboardFocus();
        const juce::Rectangle<float> waveBounds(40.0f, 593.0f,
                                                (float)getWidth() - 80.0f, 62.0f);
        if (!waveBounds.contains((float)event.x, (float)event.y))
            return;
        const int row = juce::jlimit(0, 3, sampleSelect.getSelectedId() - 1);
        if (samplePointers[(size_t)row].load() == nullptr)
            return;
        const float position = wavePositionFromX((float)event.x, waveBounds);
        const float start = sampleStart[(size_t)row].load();
        const float finish = sampleEnd[(size_t)row].load();
        selectedWaveMarker = std::abs(position - start) <= std::abs(position - finish) ? 0 : 1;
        draggedWaveMarker = selectedWaveMarker;
        dragWaveMarker(event.x, event.y);
    }

    void mouseDrag(const juce::MouseEvent& event) override
    {
        dragWaveMarker(event.x, event.y);
    }

    void mouseUp(const juce::MouseEvent&) override
    {
        draggedWaveMarker = -1;
    }

    void mouseWheelMove(const juce::MouseEvent& event,
                        const juce::MouseWheelDetails& wheel) override
    {
        const juce::Rectangle<float> waveBounds(40.0f, 593.0f,
                                                (float)getWidth() - 80.0f, 62.0f);
        if (!waveBounds.contains((float)event.x, (float)event.y))
            return;
        if (event.mods.isShiftDown())
        {
            waveViewStart = juce::jlimit(0.0f, 1.0f - 1.0f / waveZoom,
                                         waveViewStart - wheel.deltaY * (0.12f / waveZoom));
        }
        else
        {
            const float anchor = wavePositionFromX((float)event.x, waveBounds);
            waveZoom = juce::jlimit(1.0f, 32.0f,
                                    waveZoom * (wheel.deltaY > 0.0f ? 1.25f : 0.8f));
            const float newSpan = 1.0f / waveZoom;
            const float fraction = ((float)event.x - waveBounds.getX()) / waveBounds.getWidth();
            waveViewStart = juce::jlimit(0.0f, 1.0f - newSpan,
                                         anchor - fraction * newSpan);
        }
        repaint();
    }

    bool keyPressed(const juce::KeyPress& key) override
    {
        // Standard-Undo/Redo für den Channel Rack. Der Piano Roll verarbeitet
        // Ctrl+Z/Ctrl+Y selbst; Texteingaben bleiben unangetastet.
        const auto modifiers = key.getModifiers();
        if (modifiers.isCtrlDown() && !modifiers.isAltDown())
        {
            auto* focusedComponent = juce::Component::getCurrentlyFocusedComponent();
            const bool editingText = dynamic_cast<juce::TextEditor*>(focusedComponent) != nullptr;
            if (!editingText)
            {
                const int keyCode = key.getKeyCode();
                const auto character = key.getTextCharacter();
                const bool isUndo = keyCode == 'Z' || keyCode == 'z'
                                    || character == 'z' || character == 'Z';
                const bool isRedo = keyCode == 'Y' || keyCode == 'y'
                                    || character == 'y' || character == 'Y';

                if (isUndo)
                {
                    if (playlistGrid.hasUndo() && !modifiers.isShiftDown())
                    {
                        playlistGrid.undo();
                        status.setText("Playlist: Änderung rückgängig gemacht", juce::dontSendNotification);
                    }
                    else if (playlistGrid.hasRedo() && modifiers.isShiftDown())
                    {
                        playlistGrid.redo();
                        status.setText("Playlist: Änderung wiederhergestellt", juce::dontSendNotification);
                    }
                    else if (arrangerHistoryActive)
                    {
                        if (modifiers.isShiftDown()) redoArranger();
                        else undoArranger();
                    }
                    else if (mixerHistoryActive)
                    {
                        if (modifiers.isShiftDown()) redoMixer();
                        else undoMixer();
                    }
                    else if (modifiers.isShiftDown())
                        redoPattern();
                    else
                        undoPattern();
                    return true;
                }
                if (isRedo)
                {
                    if (playlistGrid.hasRedo())
                    {
                        playlistGrid.redo();
                        status.setText("Playlist: Änderung wiederhergestellt", juce::dontSendNotification);
                    }
                    else if (arrangerHistoryActive) redoArranger();
                    else if (mixerHistoryActive) redoMixer();
                    else redoPattern();
                    return true;
                }
            }
        }

        // Ctrl+Shift+R: Master-Automation-Rate auf 1.00x zurücksetzen.
        // Ctrl+Shift+1..6: schnelle Rate-Presets (0.50x, 1.00x, 2.00x, 4.00x, 0.25x, 8.00x).
        if (key.getModifiers().isCtrlDown() && key.getModifiers().isShiftDown())
        {
            const auto ch = key.getTextCharacter();

            // Ctrl+Shift+Alt+P: Wiedergabe umschalten. R: Kurve umkehren; Links/Rechts: zyklisch verschieben.
            if (key.getModifiers().isAltDown())
            {
                // Ctrl+Shift+Alt+F1..F4: Fade In, Fade Out, Pump und Invert.
                const int functionKeys[] { juce::KeyPress::F1Key, juce::KeyPress::F2Key,
                                           juce::KeyPress::F3Key, juce::KeyPress::F4Key };
                // Ctrl+Shift+Alt+F5: Master-Automationskurve sanft glätten.
                if (key.getKeyCode() == juce::KeyPress::F5Key)
                {
                    masterAutomation.softenCurve();
                    status.setText("Master-Automationskurve geglättet",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F6: Master-Automationskurve auf 100 % zurücksetzen.
                if (key.getKeyCode() == juce::KeyPress::F6Key)
                {
                    masterAutomation.applyPreset(0);
                    status.setText("Master-Automation zurückgesetzt: 100 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F7: Kurvenwerte auf den vollen Bereich 0–100 % strecken.
                if (key.getKeyCode() == juce::KeyPress::F7Key)
                {
                    const bool normalized = masterAutomation.normalizeCurve();
                    status.setText(normalized
                        ? "Master-Automation normalisiert: Wertebereich 0–100 %"
                        : "Master-Automation hat bereits einen konstanten Wert",
                        juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F8: Werte auf 10-Prozent-Schritte quantisieren.
                if (key.getKeyCode() == juce::KeyPress::F8Key)
                {
                    masterAutomation.quantizeCurve(10);
                    status.setText("Master-Automation auf 10-%-Schritte quantisiert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F13: Kurve auf ihren bisherigen Durchschnittswert abflachen.
                if (key.getKeyCode() == juce::KeyPress::F13Key)
                {
                    masterAutomation.flattenCurveToAverage();
                    status.setText("Master-Automation auf den bisherigen Mittelwert abgeflacht",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F14: Kontrast um den Mittelwert reduzieren.
                if (key.getKeyCode() == juce::KeyPress::F14Key)
                {
                    masterAutomation.adjustCurveContrast(0.75f);
                    status.setText("Master-Automationskontrast reduziert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F15: Automationskurve in zwei Durchläufen stärker glätten.
                if (key.getKeyCode() == juce::KeyPress::F15Key)
                {
                    masterAutomation.smoothCurveRepeated(2);
                    status.setText("Master-Automationskurve stärker geglättet (2 Durchläufe)",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F16: Kurve um einen halben 16-Step-Zyklus verschieben.
                if (key.getKeyCode() == juce::KeyPress::F16Key)
                {
                    masterAutomation.rotateCurveHalfCycle();
                    status.setText("Master-Automationskurve um 8 Steps verschoben",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+]: Abweichungen der Kurve am Mittelwert spiegeln.
                if (ch == ']')
                {
                    masterAutomation.mirrorCurveAroundAverage();
                    status.setText("Master-Automationskurve am Mittelwert gespiegelt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+Q: Master-Automation auf 5-%-Schritte quantisieren.
                if (ch == 'q' || ch == 'Q')
                {
                    masterAutomation.quantizeCurve(20);
                    status.setText("Master-Automation auf 5-%-Schritte quantisiert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F17: Kurve zu 25 % in Richtung 100 % mischen.
                if (key.getKeyCode() == juce::KeyPress::F17Key)
                {
                    masterAutomation.blendCurveTowardUnity(0.25f);
                    status.setText("Master-Automation um 25 % Richtung 100 % angehoben",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F18: Master-Automationswerte mit Smoothstep formen.
                if (key.getKeyCode() == juce::KeyPress::F18Key)
                {
                    masterAutomation.applySmoothStepShape();
                    status.setText("Master-Automationskurve mit Smoothstep geformt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F19: Automationswerte proportional um 10 % absenken.
                if (key.getKeyCode() == juce::KeyPress::F19Key)
                {
                    masterAutomation.attenuateCurve(0.10f);
                    status.setText("Master-Automationskurve um 10 % abgesenkt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F20: Automationswerte invertieren (0 % ↔ 100 %).
                if (key.getKeyCode() == juce::KeyPress::F20Key)
                {
                    masterAutomation.invertCurveValues();
                    status.setText("Master-Automationswerte invertiert (0 % ↔ 100 %)",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F21: Kurvenkontrast um 25 % zum Mittelpunkt komprimieren.
                if (key.getKeyCode() == juce::KeyPress::F21Key)
                {
                    masterAutomation.compressCurveContrast(0.75f);
                    status.setText("Master-Automationskontrast um 25 % komprimiert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F22: Nichtlineare Power-Kennlinie mit Exponent 1.5 anwenden.
                if (key.getKeyCode() == juce::KeyPress::F22Key)
                {
                    masterAutomation.applyPowerCurve(1.5f);
                    status.setText("Master-Automation mit Power-Kennlinie (Exponent 1,5) geformt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F23: Weiche Sinus-Easing-Kennlinie anwenden.
                if (key.getKeyCode() == juce::KeyPress::F23Key)
                {
                    masterAutomation.applySineEaseCurve();
                    status.setText("Master-Automation mit weicher Sinus-Kennlinie geformt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F24: Symmetrische kubische Ease-in-out-S-Kurve anwenden.
                if (key.getKeyCode() == juce::KeyPress::F24Key)
                {
                    masterAutomation.applyCubicEaseInOutCurve();
                    status.setText("Master-Automation mit kubischer Ease-in-out-S-Kurve geformt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+`: Master-Automation auf 25-%-Schritte quantisieren.
                if (ch == '`')
                {
                    masterAutomation.quantizeCurve(4);
                    status.setText("Master-Automation auf 25-%-Schritte quantisiert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+C/V: Master-Automationskurve kopieren/einfügen.
                if (ch == 'c' || ch == 'C')
                {
                    masterAutomation.copyCurveToClipboard();
                    status.setText("Master-Automationskurve kopiert",
                                   juce::dontSendNotification);
                    return true;
                }
                if (ch == 'v' || ch == 'V')
                {
                    const bool pasted = masterAutomation.pasteCurveFromClipboard();
                    status.setText(pasted
                        ? "Kopierte Master-Automationskurve eingefügt"
                        : "Keine kopierte Master-Automationskurve vorhanden",
                        juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+<: Zeitliche Reihenfolge der Master-Automation umkehren.
                if (ch == '<')
                {
                    masterAutomation.reverseCurveTime();
                    status.setText("Master-Automationskurve zeitlich umgekehrt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+\\: Symmetrisches Kosinus-Easing anwenden.
                if (ch == '\\')
                {
                    masterAutomation.applyCosineEaseInOutCurve();
                    status.setText("Master-Automation mit symmetrischem Kosinus-Easing geformt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+!: Normierte logistische S-Kurve anwenden.
                if (ch == '!')
                {
                    masterAutomation.applyLogisticEaseCurve(5.0f);
                    status.setText("Master-Automation mit logistischer S-Kurve geformt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+[: Exponentielle Ease-out-Kennlinie anwenden.
                if (ch == '[')
                {
                    masterAutomation.applyExponentialEaseOutCurve(3.0f);
                    status.setText("Master-Automation mit exponentieller Ease-out-Kennlinie geformt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+}: Quintisches Smootherstep mit besonders weichen Enden anwenden.
                if (ch == '}')
                {
                    masterAutomation.applyQuinticSmootherstepCurve();
                    status.setText("Master-Automation mit quintischem Smootherstep geformt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+~: Quadratisches Ease-in mit langsamem Start anwenden.
                if (ch == '~')
                {
                    masterAutomation.applyQuadraticEaseInCurve();
                    status.setText("Master-Automation mit quadratischem Ease-in geformt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+&: Quadratisches Ease-out mit sanftem Abschluss anwenden.
                if (ch == '&')
                {
                    masterAutomation.applyQuadraticEaseOutCurve();
                    status.setText("Master-Automation mit quadratischem Ease-out geformt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+%: Kubisches Ease-in mit ausgeprägt langsamem Start anwenden.
                if (ch == '%')
                {
                    masterAutomation.applyCubicEaseInCurve();
                    status.setText("Master-Automation mit kubischem Ease-in geformt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+^: Kubisches Ease-out mit sanfter Annäherung an 100 %.
                if (ch == '^')
                {
                    masterAutomation.applyCubicEaseOutCurve();
                    status.setText("Master-Automation mit kubischem Ease-out geformt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+Semikolon: Kurve auf ihren Median abflachen.
                if (ch == ';')
                {
                    masterAutomation.flattenCurveToMedian();
                    status.setText("Master-Automation auf den Median abgeflacht",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F12: lineare und glatte Interpolation umschalten.
                if (key.getKeyCode() == juce::KeyPress::F12Key)
                {
                    automationSmoothButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+F11: Kontrast der Automationskurve um den Mittelwert erhöhen.
                if (key.getKeyCode() == juce::KeyPress::F11Key)
                {
                    masterAutomation.adjustCurveContrast(1.25f);
                    status.setText("Master-Automationskontrast erhöht",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F9: Reihenfolge der Automationspunkte umkehren.
                if (key.getKeyCode() == juce::KeyPress::F9Key)
                {
                    masterAutomation.reverseCurve();
                    status.setText("Master-Automationskurve umgekehrt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F10: Kurve zyklisch um einen Step nach links verschieben.
                if (key.getKeyCode() == juce::KeyPress::F10Key)
                {
                    masterAutomation.rotateCurve(1);
                    status.setText("Master-Automationskurve um einen Step verschoben",
                                   juce::dontSendNotification);
                    return true;
                }
                for (int preset = 1; preset <= 4; ++preset)
                {
                    if (key.getKeyCode() == functionKeys[preset - 1])
                    {
                        automationPresetButtons[preset].triggerClick();
                        return true;
                    }
                }

                // Ctrl+Shift+Alt+0: Tempo und Tap-Tempo-Erfassung zurücksetzen.
                if (ch == '0')
                {
                    constexpr double defaultBpm = 140.0;
                    bpmSlider.setValue(defaultBpm, juce::sendNotification);
                    lastTempoTapMs = 0.0;
                    tempoTapCount = 0;
                    tempoTapWrite = 0;
                    status.setText("Tempo zurückgesetzt: 140 BPM",
                                   juce::dontSendNotification);
                    return true;
                }

                // Ctrl+Shift+Alt+PageUp/PageDown: Tempo in 5-BPM-Schritten ändern.
                // Ctrl+Shift+Alt+Up/Down: Tempo fein in 1-BPM-Schritten ändern.
                if (key.getKeyCode() == juce::KeyPress::pageUpKey
                    || key.getKeyCode() == juce::KeyPress::pageDownKey
                    || key.getKeyCode() == juce::KeyPress::upKey
                    || key.getKeyCode() == juce::KeyPress::downKey)
                {
                    const int keyCode = key.getKeyCode();
                    const double direction = (keyCode == juce::KeyPress::pageUpKey
                        || keyCode == juce::KeyPress::upKey) ? 1.0 : -1.0;
                    const double step = (keyCode == juce::KeyPress::pageUpKey
                        || keyCode == juce::KeyPress::pageDownKey) ? 5.0 : 1.0;
                    const double nextBpm = juce::jlimit(60.0, 200.0,
                        bpmSlider.getValue() + direction * step);
                    bpmSlider.setValue(nextBpm, juce::sendNotification);
                    status.setText("Tempo: " + juce::String(nextBpm, 0) + " BPM",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+1..8: Pattern-Bank auswählen.
                if (ch >= '1' && ch <= '8')
                {
                    const int bankId = ch - '0';
                    patternBankSelect.setSelectedId(bankId, juce::sendNotification);
                    status.setText("Pattern-BANK " + juce::String(bankId) + " ausgewählt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+9: aktuelles Pattern in ausgewählter Bank speichern.
                if (ch == '9')
                {
                    storePatternBankButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+L: Pattern aus ausgewählter Bank laden.
                if (ch == 'l' || ch == 'L')
                {
                    recallPatternBankButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+J: Pattern um einen Step nach links verschieben.
                if (ch == 'j' || ch == 'J')
                {
                    shiftLeftButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+N: Pattern um einen Step nach rechts verschieben.
                if (ch == 'n' || ch == 'N')
                {
                    shiftRightButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+X: aktuelles Pattern kopieren.
                if (ch == 'x' || ch == 'X')
                {
                    copyPatternButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+V: kopiertes Pattern einsetzen.
                if (ch == 'v' || ch == 'V')
                {
                    pastePatternButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+C: aktuelles Pattern leeren.
                if (ch == 'c' || ch == 'C')
                {
                    clearPatternButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+G: Basic-Groove laden.
                if (ch == 'g' || ch == 'G')
                {
                    grooveButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+I: alle Steps des aktuellen Patterns umkehren.
                if (ch == 'i' || ch == 'I')
                {
                    invertPatternButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+A: Accent-Groove auf aktive Steps anwenden.
                if (ch == 'a' || ch == 'A')
                {
                    accentPatternButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+U: Velocity der aktiven Steps humanisieren.
                if (ch == 'u' || ch == 'U')
                {
                    humanizeVelocityButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+W: Velocity aktiver Steps zurücksetzen.
                if (ch == 'w' || ch == 'W')
                {
                    resetVelocityButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+F: Snare-Fill ergänzen.
                if (ch == 'f' || ch == 'F')
                {
                    snareFillButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+H: Hi-Hat-Roll ergänzen.
                if (ch == 'h' || ch == 'H')
                {
                    hiHatRollButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+K: Kick-Roll ergänzen.
                if (ch == 'k' || ch == 'K')
                {
                    kickRollButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+B: Clap-Fill ergänzen.
                if (ch == 'b' || ch == 'B')
                {
                    clapFillButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+Z/Y: Pattern-Verlauf rückgängig machen / wiederherstellen.
                if (ch == 'z' || ch == 'Z')
                {
                    undoPattern();
                    return true;
                }
                if (ch == 'y' || ch == 'Y')
                {
                    redoPattern();
                    return true;
                }
                if (ch == 'o' || ch == 'O')
                {
                    recordButton.triggerClick();
                    return true;
                }
                if (ch == 't' || ch == 'T')
                {
                    tapTempoButton.triggerClick();
                    return true;
                }
                if (ch == 'm' || ch == 'M')
                {
                    const bool enabled = ! metronomeEnabled.load();
                    metronomeEnabled.store(enabled);
                    metronomeButton.setToggleState(enabled, juce::dontSendNotification);
                    metronomeButton.setButtonText(enabled ? "CLICK: ON" : "CLICK: OFF");
                    status.setText(enabled ? "Metronom eingeschaltet" : "Metronom ausgeschaltet",
                                   juce::dontSendNotification);
                    return true;
                }
                if (ch == 'p' || ch == 'P')
                {
                    if (playing.load())
                        stopButton.triggerClick();
                    else
                        playButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+Q/E: Master-Automationskurve kopieren/einsetzen.
                if (ch == 'q' || ch == 'Q')
                {
                    copyAutomationButton.triggerClick();
                    return true;
                }
                if (ch == 'e' || ch == 'E')
                {
                    pasteAutomationButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+S: lineare/glatte Automation umschalten.
                if (ch == 's' || ch == 'S')
                {
                    automationSmoothButton.triggerClick();
                    return true;
                }
                // Ctrl+Shift+Alt+D: Master-Automation auf 100 % setzen.
                if (ch == 'd' || ch == 'D')
                {
                    automationPresetButtons[0].triggerClick();
                    return true;
                }
                if (ch == 'r' || ch == 'R')
                {
                    masterAutomation.reverseCurve();
                    status.setText("Master-Automationskurve umgekehrt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+W: Step-Reihenfolge der Piano-Roll-Noten spiegeln.
                if (ch == 'w' || ch == 'W')
                {
                    pianoRoll.reverseNotesBySteps();
                    status.setText("Piano-Roll-Step-Reihenfolge umgekehrt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+J: Leiseres Piano-Roll-Echo vier Steps später ergänzen.
                if (ch == 'j' || ch == 'J')
                {
                    pianoRoll.echoNotesBySteps(4, 0.65f);
                    status.setText("Leiseres Piano-Roll-Echo vier Steps später ergänzt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+7: Viertelnoten im Piano Roll akzentuieren.
                if (ch == '7')
                {
                    pianoRoll.applyQuarterNoteAccents(1.20f, 0.90f);
                    status.setText("Piano-Roll-Groove akzentuiert: Viertelnoten +20 %, übrige Steps -10 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+8: Kleine zufällige Velocity-Abweichungen für mehr menschliche Dynamik.
                if (ch == '8')
                {
                    pianoRoll.humanizeNoteVelocities(0.08f);
                    status.setText("Piano-Roll-Velocity leicht humanisiert (zufällige Abweichung ±8 %)",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+9: Crescendo-Verlauf über die 16 Piano-Roll-Steps.
                if (ch == '9')
                {
                    pianoRoll.applyVelocityRamp(0.35f, 1.0f);
                    status.setText("Piano-Roll-Crescendo angewendet: Velocity steigt über 16 Steps von 35 % auf 100 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+2: Aktive Piano-Roll-Noten eine Oktave höher verdoppeln.
                if (ch == '2')
                {
                    pianoRoll.duplicateNotesByOctave(12);
                    status.setText("Piano-Roll-Oktav-Doubles ergänzt; Originalnoten und Velocity erhalten",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+4: Velocity-Verlauf benachbarter aktiver Noten glätten.
                if (ch == '4')
                {
                    pianoRoll.smoothNoteVelocities();
                    status.setText("Piano-Roll-Velocity geglättet: benachbarte aktive Noten sanft gemittelt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+5: Alternierende Achtelnoten im Piano Roll akzentuieren.
                if (ch == '5')
                {
                    pianoRoll.applyAlternatingStepAccents(1.12f, 0.92f);
                    status.setText("Piano-Roll-Achtelpuls angewendet: jeder zweite Step +12 %, dazwischen -8 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+6: Velocity-Spitzenwert auf 90 % normalisieren, Verhältnisse erhalten.
                if (ch == '6')
                {
                    pianoRoll.normalizeNoteVelocities(0.90f);
                    status.setText("Piano-Roll-Velocity normalisiert: Spitzenwert 90 %, Dynamikverhältnisse erhalten",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+=: Velocity-Kontrast um den Mittelwert verstärken.
                if (ch == '=')
                {
                    pianoRoll.expandNoteVelocityContrast(0.25f);
                    status.setText("Piano-Roll-Velocity-Kontrast um 25 % verstärkt; Mittelwert bleibt erhalten",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+L: Aktive Velocity-Werte auf einen definierten Dynamikbereich verteilen.
                if (ch == 'l' || ch == 'L')
                {
                    pianoRoll.fitNoteVelocitiesToRange(0.25f, 0.85f);
                    status.setText("Piano-Roll-Velocity auf den Bereich 25 % bis 85 % verteilt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F1: Tonhöhen der Piano-Roll-Melodie vertikal spiegeln.
                if (key.getKeyCode() == juce::KeyPress::F1Key)
                {
                    pianoRoll.mirrorMelodyVertically();
                    status.setText("Piano-Roll-Melodie vertikal innerhalb ihres Tonumfangs gespiegelt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F2: Decrescendo-Verlauf über die 16 Piano-Roll-Steps.
                if (key.getKeyCode() == juce::KeyPress::F2Key)
                {
                    pianoRoll.applyVelocityRamp(1.0f, 0.35f);
                    status.setText("Piano-Roll-Decrescendo angewendet: Velocity sinkt über 16 Steps von 100 % auf 35 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F3: Velocity-Dynamik aktiver Piano-Roll-Noten umkehren.
                if (key.getKeyCode() == juce::KeyPress::F3Key)
                {
                    pianoRoll.invertNoteVelocities();
                    status.setText("Piano-Roll-Velocity umgekehrt: laute Noten leise, leise Noten laut",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F24: Velocity aktiver Noten auf vier Dynamikstufen quantisieren.
                if (key.getKeyCode() == juce::KeyPress::F24Key)
                {
                    pianoRoll.quantizeNoteVelocities(4);
                    status.setText("Piano-Roll-Velocity auf vier Dynamikstufen quantisiert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+µ: Velocity aktiver Noten auf acht feinere Dynamikstufen quantisieren.
                if (ch == 0x00B5)
                {
                    pianoRoll.quantizeNoteVelocities(8);
                    status.setText("Piano-Roll-Velocity auf acht fein abgestufte Dynamikstufen quantisiert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F4: Velocity-Werte pro Tonhöhe zyklisch um einen aktiven Step rotieren.
                if (key.getKeyCode() == juce::KeyPress::F4Key)
                {
                    pianoRoll.rotateNoteVelocitiesByStep();
                    status.setText("Piano-Roll-Velocity rotiert: Dynamikwerte je Tonhöhe zyklisch verschoben",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F5: Velocity-Spitzen oberhalb 65 % mit Verhältnis 2:1 komprimieren.
                if (key.getKeyCode() == juce::KeyPress::F5Key)
                {
                    pianoRoll.compressNoteVelocityPeaks(0.65f, 2.0f);
                    status.setText("Piano-Roll-Velocity-Spitzen komprimiert: oberhalb 65 % sanft im Verhältnis 2:1",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+/: Sehr leise aktive Noten auf mindestens 30 % anheben.
                if (ch == '/')
                {
                    pianoRoll.applyNoteVelocityFloor(0.30f);
                    status.setText("Piano-Roll-Velocity-Untergrenze angewendet: aktive Noten mindestens 30 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+3: Aktive Noten je Tonhöhe schrittweise leiser machen.
                if (ch == '3')
                {
                    pianoRoll.applyProgressiveVelocityDecay(0.92f);
                    status.setText("Piano-Roll-Velocity-Decay angewendet: jede folgende Note je Tonhöhe -8 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+?: Jede dritte aktive Note je Tonhöhe akzentuieren.
                if (ch == '?')
                {
                    pianoRoll.applyEveryThirdNoteAccents(1.20f, 0.94f);
                    status.setText("Piano-Roll-Akzent angewendet: jede dritte Note je Tonhöhe +20 %, übrige -6 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+#: Abwechselnd kräftige und sanfte Anschläge je Tonhöhe.
                if (ch == '#')
                {
                    pianoRoll.applyAlternatingVelocityPulse(1.12f, 0.88f);
                    status.setText("Piano-Roll-Puls angewendet: abwechselnd +12 % und -12 % Velocity je Tonhöhe",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+): Symmetrischen Velocity-Swell je Tonhöhe anwenden.
                if (ch == ')')
                {
                    pianoRoll.applyVelocitySwell(0.85f, 1.15f);
                    status.setText("Piano-Roll-Velocity-Swell angewendet: leise Ränder, Akzent in der Mitte je Tonhöhe",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+|: Velocity je Tonhöhe zum eigenen Mittelwert ausgleichen.
                if (ch == '|')
                {
                    pianoRoll.applyVelocityCentering(0.65f);
                    status.setText("Piano-Roll-Velocity ausgeglichen: Dynamik je Tonhöhe zum Mittelwert gezogen",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F13: Offbeat-Noten im Piano Roll hervorheben.
                if (key.getKeyCode() == juce::KeyPress::F13Key)
                {
                    pianoRoll.applyOffbeatAccents(1.18f, 0.92f);
                    status.setText("Piano-Roll-Offbeats betont: Offbeats +18 %, übrige Steps -8 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+:: Gemeinsame rhythmische Velocity-Welle über 16 Steps.
                if (ch == ':')
                {
                    pianoRoll.applyStepVelocityWave(0.14f);
                    status.setText("Piano-Roll-Velocity-Welle angewendet: rhythmischer Puls über 16 Steps (±14 %)",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F14: 3-3-2-Groove-Akzente über 16 Steps.
                if (key.getKeyCode() == juce::KeyPress::F14Key)
                {
                    pianoRoll.applyThreeThreeTwoVelocityGroove(1.18f, 0.94f);
                    status.setText("Piano-Roll-3-3-2-Groove angewendet: Akzent auf Steps 1, 4, 7, 9, 12 und 15",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+F15: Viertelnoten-Akzente (Four-on-the-floor).
                if (key.getKeyCode() == juce::KeyPress::F15Key)
                {
                    pianoRoll.applyFourOnFloorVelocityGroove(1.15f, 0.95f);
                    status.setText("Piano-Roll-Four-on-the-floor: Viertelnoten +15 %, übrige Steps -5 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+§: 3-2-Clave-Akzente auf das Piano Roll anwenden.
                if (ch == 0x00A7)
                {
                    pianoRoll.applyThreeTwoClaveVelocityGroove(1.18f, 0.94f);
                    status.setText("Piano-Roll-3-2-Clave angewendet: Akzente auf Steps 1, 4, 7, 9 und 12",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+¶: Späte 16tel-Offbeats vor jedem Beat akzentuieren.
                if (ch == 0x00B6)
                {
                    pianoRoll.applyLateSixteenthAccents(1.20f, 0.96f);
                    status.setText("Piano-Roll-16tel-Upbeats betont: Steps 4, 8, 12 und 16 +20 %, übrige Steps -4 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+¤: Backbeat auf den Beats 2 und 4 akzentuieren.
                if (ch == 0x00A4)
                {
                    pianoRoll.applyBackbeatAccents(1.18f, 0.97f);
                    status.setText("Piano-Roll-Backbeat angewendet: Steps 5 und 13 +18 %, übrige Steps -3 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+@: Gleichmäßigen Dreier-Puls über 16 Steps anwenden.
                if (ch == '@')
                {
                    pianoRoll.applyTripletFeelAccents(1.16f, 0.95f);
                    status.setText("Piano-Roll-Dreier-Puls angewendet: jeder dritte Step +16 %, übrige aktive Steps -5 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+{: Achtel-Offbeats im 16-Step-Raster akzentuieren.
                if (ch == '{')
                {
                    pianoRoll.applyEighthNoteOffbeatAccents(1.17f, 0.96f);
                    status.setText("Piano-Roll-Achtel-Offbeats betont: Steps 3, 7, 11 und 15 +17 %, übrige aktive Steps -4 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+°: Vierstufige Velocity-Form innerhalb jedes Beats anwenden.
                if (ch == 0x00B0)
                {
                    pianoRoll.applyBeatPulseVelocity();
                    status.setText("Piano-Roll-Beat-Puls angewendet: je Beat 88 %, 100 %, 94 % und 82 % der bisherigen Velocity",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+¬: Velocity sanft nach Tonhöhenbereich ausbalancieren.
                if (ch == 0x00AC)
                {
                    pianoRoll.applyPitchRegisterVelocityBalance(0.90f, 1.10f);
                    status.setText("Piano-Roll-Tonhöhen-Balance angewendet: Velocity skaliert je nach Tonhöhenzeile sanft von 90 % bis 110 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+¡: Achtel-Offbeats als leise Ghost-Notes formen.
                if (ch == 0x00A1)
                {
                    pianoRoll.applyOffbeatGhostNotes(0.55f);
                    status.setText("Piano-Roll-Ghost-Notes angewendet: Achtel-Offbeats auf Steps 3, 7, 11 und 15 auf 55 % reduziert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+¦: Gemeinsamen Velocity-Swell über den gesamten Takt formen.
                if (ch == 0x00A6)
                {
                    pianoRoll.applyGlobalVelocitySwell();
                    status.setText("Piano-Roll-Dynamikbogen angewendet: Velocity steigt von 35 % zur Taktmitte auf 100 % und fällt bis zum Taktende auf 35 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+¢: Spitzen der aktiven Piano-Roll-Velocity auf 85 % begrenzen.
                if (ch == 0x00A2)
                {
                    pianoRoll.applyNoteVelocityCeiling(0.85f);
                    status.setText("Piano-Roll-Velocity-Limiter angewendet: aktive Noten auf maximal 85 % begrenzt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+£: Durchschnittsvelocity aktiver Piano-Roll-Noten auf 70 % normieren.
                if (ch == 0x00A3)
                {
                    pianoRoll.normalizeNoteVelocityMean(0.70f);
                    status.setText("Piano-Roll-Durchschnittsvelocity auf 70 % normalisiert; Dynamikverhältnisse soweit möglich erhalten",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+¥: Dynamikspanne aktiver Noten um den Mittelwert halbieren.
                if (ch == 0x00A5)
                {
                    pianoRoll.compressNoteVelocityDynamics(0.50f);
                    status.setText("Piano-Roll-Dynamik komprimiert: Velocity-Abstände zum Mittelwert um 50 % reduziert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+¨: Velocity-Kontrast aktiver Noten um 50 % verstärken.
                if (ch == 0x00A8)
                {
                    pianoRoll.expandNoteVelocityContrast(0.50f);
                    status.setText("Piano-Roll-Velocity-Kontrast um 50 % verstärkt; Mittelwert bleibt soweit möglich erhalten",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+±: Aktive Velocity-Werte auf einen praxisnahen Bereich begrenzen.
                if (ch == 0x00B1)
                {
                    pianoRoll.clampNoteVelocityRange(0.20f, 0.90f);
                    status.setText("Piano-Roll-Velocity begrenzt: aktive Noten liegen jetzt zwischen 20 % und 90 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+~: Sanfte Velocity-Kurve für aktive Noten anwenden.
                if (ch == 0x007E)
                {
                    pianoRoll.applyNoteVelocityCurve(0.80f);
                    status.setText("Sanfte Piano-Roll-Velocity-Kurve angewendet: mittlere Anschläge angehoben, Spitzen unverändert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+†: Velocity aktiver Noten auf 16 feine Dynamikstufen quantisieren.
                if (ch == 0x2020)
                {
                    pianoRoll.quantizeNoteVelocities(16);
                    status.setText("Piano-Roll-Velocity auf 16 feine Dynamikstufen quantisiert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+‡: Velocity aktiver Noten auf 12 ausgewogene Dynamikstufen quantisieren.
                if (ch == 0x2021)
                {
                    pianoRoll.quantizeNoteVelocities(12);
                    status.setText("Piano-Roll-Velocity auf 12 ausgewogene Dynamikstufen quantisiert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+‰: Velocity aktiver Noten auf 24 besonders feine Dynamikstufen quantisieren.
                if (ch == 0x2030)
                {
                    pianoRoll.quantizeNoteVelocities(24);
                    status.setText("Piano-Roll-Velocity auf 24 besonders feine Dynamikstufen quantisiert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+©: Erste und letzte Note jeder Tonhöhe als Phrase artikulieren.
                if (ch == 0x00A9)
                {
                    pianoRoll.applyPitchPhraseArticulation(1.15f, 0.90f);
                    status.setText("Piano-Roll-Phrasierung angewendet: erster Einsatz je Tonhöhe +15 %, letzter -10 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+®: Mitte jeder Tonhöhenphrase dezent akzentuieren.
                if (ch == 0x00AE)
                {
                    pianoRoll.applyPitchPhraseCenterAccents(1.12f);
                    status.setText("Piano-Roll-Phrasenmitte betont: mittlere Note je Tonhöhe +12 % (bei gerader Notenzahl beide mittleren)",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+™: Innere Noten jeder Tonhöhenphrase sanft zurücknehmen.
                if (ch == 0x2122)
                {
                    pianoRoll.softenPitchPhraseInterior(0.92f);
                    status.setText("Piano-Roll-Phraseninneres sanft zurückgenommen: innere Noten -8 %, Anfang und Ende unverändert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+⁂: Wiedereinsätze nach Pausen je Tonhöhe akzentuieren.
                if (ch == 0x2042)
                {
                    pianoRoll.accentPitchPhraseReentries(1.10f);
                    status.setText("Piano-Roll-Wiedereinsätze nach Pausen betont: Noten nach mindestens einem freien Step +10 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+«: Letzte drei Einsätze jeder Tonhöhe als Decrescendo formen.
                if (ch == 0x00AB)
                {
                    pianoRoll.applyPitchPhraseTailDecrescendo();
                    status.setText("Piano-Roll-Phrasenende als Decrescendo geformt: letzte drei Einsätze je Tonhöhe -6 %, -12 % und -18 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+·: Noten direkt vor Pausen je Tonhöhe sanft zurücknehmen.
                if (ch == 0x00B7)
                {
                    pianoRoll.softenPitchPhrasePreGapNotes(0.90f);
                    status.setText("Piano-Roll-Pausenübergänge geglättet: letzte Note vor jeder Lücke je Tonhöhe -10 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+¿: Isolierte Einzelnoten je Tonhöhe dezent akzentuieren.
                if (ch == 0x00BF)
                {
                    pianoRoll.accentPitchPhraseIsolatedNotes(1.08f);
                    status.setText("Piano-Roll-Einzelnoten betont: isolierte Noten ohne direkte Nachbarn je Tonhöhe +8 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+⁎: Wiedereinsätze nach längeren Pausen je Tonhöhe stärker akzentuieren.
                if (ch == 0x204E)
                {
                    pianoRoll.accentPitchPhraseLongGapReentries(1.15f);
                    status.setText("Piano-Roll-Phrasenstarts nach längeren Pausen betont: Wiedereinsätze nach mindestens zwei freien Steps +15 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+✦: Zweite Note jedes direkt benachbarten Notenpaars akzentuieren.
                if (ch == 0x2726)
                {
                    pianoRoll.accentSecondNotesOfAdjacentPairs(1.08f);
                    status.setText("Piano-Roll-Paarakzente angewendet: zweite Note jedes direkt benachbarten Paars je Tonhöhe +8 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+◆: Wiedereinsatz-Akzent proportional zur Pausenlänge formen.
                if (ch == 0x25C6)
                {
                    pianoRoll.accentGapLengthReentries(0.04f, 1.20f);
                    status.setText("Piano-Roll-Pausenlängen-Akzente angewendet: Wiedereinsätze erhalten pro freiem Step +4 %, maximal +20 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+※: Dichte gleichzeitig gespielte Akkorde dynamisch ausgleichen.
                if (ch == 0x203B)
                {
                    pianoRoll.compensateChordDensityVelocity(0.04f, 0.25f);
                    status.setText("Akkord-Dichteausgleich angewendet: pro zusätzlicher gleichzeitiger Note -4 % Velocity, maximal -25 % je Step",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+∴: Aufeinanderfolgende Wiederholungen derselben Tonhöhe sanft absenken.
                if (ch == 0x2234)
                {
                    pianoRoll.softenConsecutiveNoteRepeats(0.05f, 0.20f);
                    status.setText("Wiederholungs-Dämpfung angewendet: aufeinanderfolgende Noten derselben Tonhöhe je Fortsetzung -5 % Velocity, maximal -20 %",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+∵: Außenstimmen von Akkorden hervorheben.
                if (ch == 0x2235)
                {
                    pianoRoll.accentChordVoicingExtremes(0.10f, 0.05f);
                    status.setText("Akkord-Stimmenführung betont: tiefste und höchste Note +10 %, Innenstimmen -5 % Velocity",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+∻: Tiefste Stimme jedes Akkords als Bassanker betonen.
                if (ch == 0x223B)
                {
                    pianoRoll.accentChordBassAnchors(0.12f);
                    status.setText("Akkord-Bassanker betont: tiefste Note jedes Mehrklangs +12 % Velocity; übrige Stimmen und Einzelnoten unverändert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+∼: Akkordstimmen von unten nach oben dynamisch staffeln.
                if (ch == 0x223C)
                {
                    pianoRoll.applyAscendingChordVoiceRise(0.03f, 0.15f);
                    status.setText("Aufsteigende Akkord-Staffelung angewendet: +3 % Velocity je höhere Stimme, maximal +15 %; tiefste Stimme unverändert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+≋: Mittlere Stimme(n) jedes Mehrklangs hervorheben.
                if (ch == 0x224B)
                {
                    pianoRoll.accentChordMiddleVoices(0.08f);
                    status.setText("Akkord-Mittelstimmen betont: mittlere Stimme bzw. beide mittleren Stimmen +8 % Velocity; Einzelnoten unverändert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+∽: Nur die höchste Stimme jedes Mehrklangs hervorheben.
                if (ch == 0x223D)
                {
                    pianoRoll.accentChordTopVoices(0.10f);
                    status.setText("Akkord-Oberstimme betont: höchste Note jedes Mehrklangs +10 % Velocity; übrige Stimmen und Einzelnoten unverändert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+∷: Velocity-Abstände innerhalb jedes Akkords komprimieren.
                if (ch == 0x2237)
                {
                    pianoRoll.compressChordVelocitySpread(0.30f);
                    status.setText("Akkord-Dynamik geglättet: Velocity-Unterschiede je Akkord um 30 % komprimiert, Mittelwert erhalten",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+⁜: Leise aktive Noten sanft Richtung 55 % anheben.
                if (ch == 0x205C)
                {
                    pianoRoll.liftQuietNoteVelocities(0.55f, 0.25f);
                    status.setText("Leise Noten angehoben: Velocity unter 55 % um 25 % des Abstands zur Schwelle erhöht; lautere Noten unverändert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+∺: Velocity-Kontrast innerhalb jedes Akkords erweitern.
                if (ch == 0x223A)
                {
                    pianoRoll.expandChordVelocitySpread(0.20f);
                    status.setText("Akkord-Dynamik erweitert: Velocity-Abstände je Akkord um 20 % vergrößert; Mittelwert vor Clamping erhalten",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+Backspace: Dynamik aktiver Piano-Roll-Noten spiegeln.
                if (key.getKeyCode() == juce::KeyPress::backspaceKey)
                {
                    pianoRoll.invertNoteVelocities();
                    status.setText("Velocity der aktiven Piano-Roll-Noten gespiegelt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt++/-: Velocity aller aktiven Piano-Roll-Noten skalieren.
                if (ch == '+')
                {
                    pianoRoll.scaleNoteVelocities(1.10f);
                    status.setText("Velocity aller aktiven Piano-Roll-Noten um 10 % erhöht",
                                   juce::dontSendNotification);
                    return true;
                }
                if (ch == '-')
                {
                    pianoRoll.scaleNoteVelocities(0.90f);
                    status.setText("Velocity aller aktiven Piano-Roll-Noten um 10 % reduziert",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+,/. : Piano-Roll-Noten zyklisch um einen Step verschieben.
                if (ch == ',')
                {
                    pianoRoll.shiftNotesBySteps(-1);
                    status.setText("Piano-Roll-Noten einen Step nach links verschoben",
                                   juce::dontSendNotification);
                    return true;
                }
                if (ch == '.')
                {
                    pianoRoll.shiftNotesBySteps(1);
                    status.setText("Piano-Roll-Noten einen Step nach rechts verschoben",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+Pos1/Ende: Piano-Roll-Noten chromatisch transponieren.
                if (key.getKeyCode() == juce::KeyPress::homeKey)
                {
                    pianoRoll.transposeNotes(1);
                    status.setText("Piano-Roll-Noten um einen Halbton angehoben",
                                   juce::dontSendNotification);
                    return true;
                }
                if (key.getKeyCode() == juce::KeyPress::endKey)
                {
                    pianoRoll.transposeNotes(-1);
                    status.setText("Piano-Roll-Noten um einen Halbton abgesenkt",
                                   juce::dontSendNotification);
                    return true;
                }
                // Ctrl+Shift+Alt+Bild auf/ab: Piano-Roll-Noten oktavweise transponieren.
                if (key.getKeyCode() == juce::KeyPress::pageUpKey)
                {
                    pianoRoll.transposeNotes(12);
                    status.setText("Piano-Roll-Noten um eine Oktave angehoben",
                                   juce::dontSendNotification);
                    return true;
                }
                if (key.getKeyCode() == juce::KeyPress::pageDownKey)
                {
                    pianoRoll.transposeNotes(-12);
                    status.setText("Piano-Roll-Noten um eine Oktave abgesenkt",
                                   juce::dontSendNotification);
                    return true;
                }
                if (key.getKeyCode() == juce::KeyPress::deleteKey
                    || key.getKeyCode() == juce::KeyPress::backspaceKey)
                {
                    pianoRoll.clearAllNotes();
                    status.setText("Piano Roll geleert", juce::dontSendNotification);
                    return true;
                }
                if (key.getKeyCode() == juce::KeyPress::leftKey
                    || key.getKeyCode() == juce::KeyPress::rightKey)
                {
                    const bool toRight = key.getKeyCode() == juce::KeyPress::rightKey;
                    masterAutomation.rotateCurve(toRight ? -1 : 1);
                    status.setText(toRight
                        ? "Master-Automationskurve nach rechts verschoben"
                        : "Master-Automationskurve nach links verschoben",
                        juce::dontSendNotification);
                    return true;
                }
            }

            if (key.getKeyCode() == juce::KeyPress::homeKey)
            {
                automationRateSlider.setValue(0.10, juce::sendNotification);
                status.setText("Master-Automation Rate: Minimum 0.10x", juce::dontSendNotification);
                return true;
            }
            if (key.getKeyCode() == juce::KeyPress::endKey)
            {
                automationRateSlider.setValue(8.00, juce::sendNotification);
                status.setText("Master-Automation Rate: Maximum 8.00x", juce::dontSendNotification);
                return true;
            }
            if (key.getKeyCode() == juce::KeyPress::upKey
                || key.getKeyCode() == juce::KeyPress::downKey)
            {
                const double increment = key.getModifiers().isAltDown() ? 0.25 : 0.05;
                const double direction = key.getKeyCode() == juce::KeyPress::upKey ? 1.0 : -1.0;
                const double nextRate = juce::jlimit(0.10, 8.0,
                    automationRateSlider.getValue() + direction * increment);
                automationRateSlider.setValue(nextRate, juce::sendNotification);
                return true;
            }

            if (ch == 'r' || ch == 'R')
            {
                automationRateSlider.setValue(1.0, juce::sendNotification);
                status.setText("Master-Automation Rate auf 1.00x zurückgesetzt",
                              juce::dontSendNotification);
                return true;
            }

            const double ratePresets[6] { 0.50, 1.00, 2.00, 4.00, 0.25, 8.00 };
            if (ch >= '1' && ch <= '6')
            {
                const double preset = ratePresets[ch - '1'];
                automationRateSlider.setValue(preset, juce::sendNotification);
                status.setText("Automation Rate-Preset: " + juce::String(preset, 2) + "x",
                              juce::dontSendNotification);
                return true;
            }
        }

        if (key.getKeyCode() != juce::KeyPress::leftKey
            && key.getKeyCode() != juce::KeyPress::rightKey)
            return false;
        const int row = juce::jlimit(0, 3, sampleSelect.getSelectedId() - 1);
        if (samplePointers[(size_t)row].load() == nullptr)
            return false;
        const float step = key.getModifiers().isShiftDown() ? 0.0001f : 0.001f;
        const float direction = key.getKeyCode() == juce::KeyPress::rightKey ? 1.0f : -1.0f;
        const float start = sampleStart[(size_t)row].load();
        const float finish = sampleEnd[(size_t)row].load();
        if (selectedWaveMarker == 1)
            endSliders[row].setValue(juce::jlimit((double)start + 0.0001,
                                                  1.0, (double)finish + direction * step));
        else
            startSliders[row].setValue(juce::jlimit(0.0,
                (double)finish - 0.0001, (double)start + direction * step));
        repaint();
        return true;
    }

    float wavePositionFromX(float x, const juce::Rectangle<float>& bounds) const
    {
        return juce::jlimit(0.0f, 1.0f,
            waveViewStart + ((x - bounds.getX()) / bounds.getWidth()) / waveZoom);
    }

    void dragWaveMarker(int mouseX, int mouseY)
    {
        const juce::Rectangle<float> waveBounds(40.0f, 593.0f,
                                                (float)getWidth() - 80.0f, 62.0f);
        if (draggedWaveMarker < 0 || !waveBounds.contains((float)mouseX, (float)mouseY)) return;
        const int row = juce::jlimit(0, 3, sampleSelect.getSelectedId() - 1);
        if (samplePointers[(size_t)row].load() == nullptr) return;
        const float position = wavePositionFromX((float)mouseX, waveBounds);
        const float start = sampleStart[(size_t)row].load();
        const float finish = sampleEnd[(size_t)row].load();
        if (draggedWaveMarker == 0)
            startSliders[row].setValue(juce::jlimit(0.0, (double)finish - 0.0001, (double)position));
        else
            endSliders[row].setValue(juce::jlimit((double)start + 0.0001, 1.0, (double)position));
        repaint();
    }

    void shiftPattern(int direction)
    {
        std::array<std::array<bool, 16>, 4> shifted {};
        std::array<std::array<float, 16>, 4> shiftedVelocities {};
        for (int row = 0; row < 4; ++row)
        {
            for (int col = 0; col < 16; ++col)
            {
                const int sourceCol = (col - direction + 16) % 16;
                shifted[(size_t)row][(size_t)col] =
                    steps[row][sourceCol].load();
                shiftedVelocities[(size_t)row][(size_t)col] =
                    stepVelocities[(size_t)row][(size_t)sourceCol].load();
            }
        }

        for (int row = 0; row < 4; ++row)
        {
            for (int col = 0; col < 16; ++col)
            {
                const bool active = shifted[(size_t)row][(size_t)col];
                steps[row][col].store(active);
                stepVelocities[(size_t)row][(size_t)col].store(
                    shiftedVelocities[(size_t)row][(size_t)col]);
                if (stepButtons[row][col] != nullptr)
                    stepButtons[row][col]->setToggleState(
                        active, juce::dontSendNotification);
            }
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
        stopButton.setBounds(transport.removeFromLeft(75));
        transport.removeFromLeft(6);
        metronomeButton.setBounds(transport.removeFromLeft(100));
        transport.removeFromLeft(10);
        bpmLabel.setBounds(transport.removeFromLeft(40));
        bpmSlider.setBounds(transport.removeFromLeft(150));
        transport.removeFromLeft(20);
        loadButton.setBounds(transport.removeFromLeft(112));
        transport.removeFromLeft(8);
        swingLabel.setBounds(transport.removeFromLeft(52));
        swingSlider.setBounds(transport.removeFromLeft(125));
        transport.removeFromLeft(8);
        savePatternButton.setBounds(transport.removeFromLeft(112));
        transport.removeFromLeft(5);
        loadPatternButton.setBounds(transport.removeFromLeft(112));
        transport.removeFromLeft(10);
        for (int i = 0; i < 4; ++i)
        {
            envelopeLabels[i].setBounds(transport.removeFromLeft(16));
            envelopeSliders[i].setBounds(transport.removeFromLeft(72));
            transport.removeFromLeft(4);
        }

        area.removeFromTop(8);
        status.setBounds(area.removeFromTop(22));

        area.removeFromTop(12);
        auto rackHeader = area.removeFromTop(30);
        rackTitle.setBounds(rackHeader.removeFromLeft(220));
        clearPatternButton.setBounds(rackHeader.removeFromLeft(88).reduced(2, 1));
        grooveButton.setBounds(rackHeader.removeFromLeft(112).reduced(2, 1));
        invertPatternButton.setBounds(rackHeader.removeFromLeft(76).reduced(2, 1));
        copyPatternButton.setBounds(rackHeader.removeFromLeft(68).reduced(2, 1));
        pastePatternButton.setBounds(rackHeader.removeFromLeft(68).reduced(2, 1));
        shiftLeftButton.setBounds(rackHeader.removeFromLeft(76).reduced(2, 1));
        shiftRightButton.setBounds(rackHeader.removeFromLeft(76).reduced(2, 1));
        reversePatternButton.setBounds(rackHeader.removeFromLeft(88).reduced(2, 1));
        undoPatternButton.setBounds(rackHeader.removeFromLeft(64).reduced(2, 1));
        redoPatternButton.setBounds(rackHeader.removeFromLeft(64).reduced(2, 1));
        velocityLabel.setBounds(rackHeader.removeFromLeft(58));
        velocitySlider.setBounds(rackHeader.removeFromLeft(180).reduced(1, 3));
        stepPosition.setBounds(rackHeader.removeFromRight(110));

        area.removeFromTop(6);
        auto bankRow = area.removeFromTop(26);
        bankRow.removeFromLeft(220);
        patternBankSelect.setBounds(bankRow.removeFromLeft(110).reduced(1, 1));
        bankRow.removeFromLeft(6);
        storePatternBankButton.setBounds(bankRow.removeFromLeft(112).reduced(1, 1));
        bankRow.removeFromLeft(5);
        recallPatternBankButton.setBounds(bankRow.removeFromLeft(118).reduced(1, 1));
        bankRow.removeFromLeft(8);
        savePatternBanksButton.setBounds(bankRow.removeFromLeft(108).reduced(1, 1));
        bankRow.removeFromLeft(5);
        loadPatternBanksButton.setBounds(bankRow.removeFromLeft(108).reduced(1, 1));
        bankRow.removeFromLeft(8);
        swingPresetSelect.setBounds(bankRow.removeFromLeft(112).reduced(1, 1));
        bankRow.removeFromLeft(8);
        accentPatternButton.setBounds(bankRow.removeFromLeft(116).reduced(1, 1));
        bankRow.removeFromLeft(5);
        humanizeVelocityButton.setBounds(bankRow.removeFromLeft(112).reduced(1, 1));
        bankRow.removeFromLeft(5);
        resetVelocityButton.setBounds(bankRow.removeFromLeft(100).reduced(1, 1));
        bankRow.removeFromLeft(5);
        snareFillButton.setBounds(bankRow.removeFromLeft(104).reduced(1, 1));
        bankRow.removeFromLeft(5);
        hiHatRollButton.setBounds(bankRow.removeFromLeft(104).reduced(1, 1));

        area.removeFromTop(5);
        auto fillRow = area.removeFromTop(25);
        kickRollButton.setBounds(fillRow.removeFromLeft(104).reduced(1, 1));
        fillRow.removeFromLeft(5);
        clapFillButton.setBounds(fillRow.removeFromLeft(104).reduced(1, 1));
        fillRow.removeFromLeft(5);
        discoGrooveButton.setBounds(fillRow.removeFromLeft(118).reduced(1, 1));
        fillRow.removeFromLeft(5);
        boomBapButton.setBounds(fillRow.removeFromLeft(104).reduced(1, 1));
        fillRow.removeFromLeft(5);
        trapGrooveButton.setBounds(fillRow.removeFromLeft(112).reduced(1, 1));
        fillRow.removeFromLeft(5);
        ghostNotesButton.setBounds(fillRow.removeFromLeft(112).reduced(1, 1));
        fillRow.removeFromLeft(5);
        arpeggiateButton.setBounds(fillRow.removeFromLeft(112).reduced(1, 1));
        fillRow.removeFromLeft(5);
        arpeggiateEighthButton.setBounds(fillRow.removeFromLeft(84).reduced(1, 1));
        fillRow.removeFromLeft(5);
        arpeggiateQuarterButton.setBounds(fillRow.removeFromLeft(84).reduced(1, 1));
        fillRow.removeFromLeft(12);
        pianoGateLabel.setBounds(fillRow.removeFromLeft(76).reduced(1, 1));
        pianoGateSlider.setBounds(fillRow.removeFromLeft(170).reduced(1, 1));

        area.removeFromTop(6);

        const int labelWidth = 62;
        const int sampleButtonWidth = 48;
        const int previewButtonWidth = 42;
        const int channelVolumeWidth = 62;
        const int panWidth = 46;
        const int muteWidth = 24;
        const int soloWidth = 24;
        const int pitchWidth = 58;
        const int trimWidth = 42;
        const int reverseWidth = 40;
        const int chokeWidth = 48;
        const int trackSwingWidth = 42;
        const int gap = 3;
        const int stepWidth =
            (area.getWidth() - labelWidth - sampleButtonWidth
             - previewButtonWidth - channelVolumeWidth - panWidth - muteWidth
             - soloWidth - pitchWidth - 2 * trimWidth - reverseWidth - chokeWidth
             - trackSwingWidth - 28 * gap) / 16;

        for (int row = 0; row < 4; ++row)
        {
            auto line = area.removeFromTop(42);

            channelLabels[row].setBounds(
                line.removeFromLeft(labelWidth));
            line.removeFromLeft(gap);
            sampleButtons[row].setBounds(
                line.removeFromLeft(sampleButtonWidth).reduced(0, 7));
            line.removeFromLeft(gap);
            previewButtons[row].setBounds(
                line.removeFromLeft(previewButtonWidth).reduced(0, 7));
            line.removeFromLeft(gap);
            channelVolumes[row].setBounds(
                line.removeFromLeft(channelVolumeWidth).reduced(1, 10));
            line.removeFromLeft(gap);
            panSliders[row].setBounds(
                line.removeFromLeft(panWidth).reduced(1, 10));
            line.removeFromLeft(gap);
            muteButtons[row].setBounds(line.removeFromLeft(muteWidth).reduced(0, 8));
            line.removeFromLeft(gap);
            soloButtons[row].setBounds(line.removeFromLeft(soloWidth).reduced(0, 8));
            line.removeFromLeft(gap);
            pitchSliders[row].setBounds(
                line.removeFromLeft(pitchWidth).reduced(0, 7));
            line.removeFromLeft(gap);
            startSliders[row].setBounds(line.removeFromLeft(trimWidth).reduced(0, 13));
            line.removeFromLeft(gap);
            endSliders[row].setBounds(line.removeFromLeft(trimWidth).reduced(0, 13));
            line.removeFromLeft(gap);
            reverseButtons[row].setBounds(line.removeFromLeft(reverseWidth).reduced(0, 7));
            line.removeFromLeft(gap);
            chokeGroups[row].setBounds(line.removeFromLeft(chokeWidth).reduced(0, 7));
            line.removeFromLeft(gap);
            trackSwingSliders[row].setBounds(line.removeFromLeft(trackSwingWidth).reduced(0, 12));
            line.removeFromLeft(gap);

            for (int col = 0; col < 16; ++col)
            {
                stepButtons[row][col]->setBounds(
                    line.removeFromLeft(stepWidth));

                line.removeFromLeft(gap);
            }

            area.removeFromTop(4);
        }

        area.removeFromTop(12);
        wavePreviewButton.setBounds(40, 560, 92, 26);
        fadeInLabel.setBounds(145, 560, 58, 26);
        fadeInSlider.setBounds(202, 560, 145, 26);
        fadeOutLabel.setBounds(355, 560, 65, 26);
        fadeOutSlider.setBounds(420, 560, 155, 26);
        sampleSelect.setBounds(getWidth() - 205, 560, 150, 26);
        volume.setBounds(area.removeFromTop(28));

        area.removeFromTop(12);
        fxTitle.setBounds(40, 825, 360, 24);
        const int fxX[] { 40, 480, 920 };
        for (int i = 0; i < 3; ++i)
        {
            fxLabels[i].setBounds(fxX[i], 860, 105, 24);
            fxSliders[i].setBounds(fxX[i] + 108, 858, 300, 26);
        }
        limiterButton.setBounds(40, 912, 155, 24);
        limiterLabel.setBounds(220, 912, 70, 24);
        limiterSlider.setBounds(290, 910, 310, 26);
        metronomeLevelLabel.setBounds(650, 912, 100, 24);
        metronomeLevelSlider.setBounds(755, 910, 220, 26);
        tapTempoButton.setBounds(1000, 908, 125, 30);
        keyboard.setBounds(40, 950, getWidth() - 80, 62);
        pianoRoll.setBounds(40, 1020, getWidth() - 80, 190);
        masterAutomation.setBounds(40, 1220, getWidth() - 80, 90);
        for (int i = 0; i < 5; ++i)
            automationPresetButtons[i].setBounds(40 + i * 104, 1312, 96, 26);
        copyAutomationButton.setBounds(570, 1312, 112, 26);
        pasteAutomationButton.setBounds(690, 1312, 112, 26);
        automationSmoothButton.setBounds(810, 1312, 112, 26);
        reverseAutomationButton.setBounds(930, 1312, 132, 26);
        rotateAutomationLeftButton.setBounds(1070, 1312, 104, 26);
        rotateAutomationRightButton.setBounds(1180, 1312, 112, 26);
        automationRateLabel.setBounds(1300, 1312, 42, 26);
        automationRateSlider.setBounds(1342, 1312, 90, 26);
        arrangerTitle.setBounds(40, 1348, 330, 24);
        arrangerPlaybackLabel.setBounds(380, 1348, 420, 24);
        for (int slot = 0; slot < 8; ++slot)
        {
            arrangerSlotButtons[slot].setBounds(40 + slot * 112, 1378, 104, 34);
            arrangerRecallButtons[slot].setBounds(40 + slot * 112, 1416, 104, 26);
            arrangerClearButtons[slot].setBounds(40 + slot * 112, 1446, 104, 24);
            arrangerDuplicateButtons[slot].setBounds(40 + slot * 112, 1472, 104, 24);
            arrangerMoveLeftButtons[slot].setBounds(40 + slot * 112, 1498, 49, 22);
            arrangerMoveRightButtons[slot].setBounds(95 + slot * 112, 1498, 49, 22);
            arrangerPlaySlotButtons[slot].setBounds(40 + slot * 112, 1524, 104, 24);
        }
        playSongButton.setBounds(960, 1378, 150, 34);
        loopSongButton.setBounds(1120, 1378, 130, 34);
        saveSongButton.setBounds(960, 1416, 135, 26);
        loadSongButton.setBounds(1105, 1416, 135, 26);
        exportWavButton.setBounds(1250, 1416, 150, 26);
        exportSongButton.setBounds(1250, 1378, 150, 34);
        recordButton.setBounds(40, 1560, 150, 28);
        recordingInfo.setBounds(205, 1560, getWidth() - 245, 28);
        playlistGrid.setBounds(40, 1595, getWidth() - 80, 190);
    }

    void startLiveRecording()
    {
        if (sampleRate <= 0.0 || recordingActive.load())
            return;

        auto folder = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                          .getChildFile("MintStudio Recordings");
        if (!folder.createDirectory())
        {
            status.setText("Aufnahmeordner konnte nicht erstellt werden", juce::dontSendNotification);
            return;
        }

        const auto stamp = juce::Time::getCurrentTime().formatted("%Y%m%d_%H%M%S");
        recordingFile = folder.getNonexistentChildFile("MintStudio_" + stamp, ".wav", false);
        std::unique_ptr<juce::FileOutputStream> stream(recordingFile.createOutputStream());
        if (stream == nullptr)
        {
            status.setText("WAV-Aufnahme konnte nicht angelegt werden", juce::dontSendNotification);
            return;
        }

        juce::WavAudioFormat wav;
        auto writer = std::unique_ptr<juce::AudioFormatWriter>(
            wav.createWriterFor(stream.get(), sampleRate, 2, 24, {}, 0));
        if (writer == nullptr)
        {
            status.setText("WAV-Aufnahme-Encoder konnte nicht gestartet werden", juce::dontSendNotification);
            return;
        }
        stream.release(); // Der AudioFormatWriter übernimmt den Stream.

        {
            const juce::ScopedLock recordingGuard(recordingLock);
            recordingWriter = std::make_unique<juce::AudioFormatWriter::ThreadedWriter>(
                writer.release(), recordingThread, 32768);
            recordingActive.store(recordingWriter != nullptr);
        }

        if (recordingActive.load())
        {
            recordButton.setButtonText("STOP RECORDING");
            recordButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xffb33b45));
            recordingInfo.setText("AUFNAHME: " + recordingFile.getFullPathName(), juce::dontSendNotification);
            status.setText("Live-Aufnahme gestartet – Stereo WAV, 24 Bit", juce::dontSendNotification);
        }
    }

    void stopLiveRecording()
    {
        bool hadRecording = false;
        {
            const juce::ScopedLock recordingGuard(recordingLock);
            hadRecording = recordingActive.exchange(false);
            recordingWriter.reset(); // ThreadedWriter leert den Puffer und schließt die WAV-Datei.
        }

        if (recordButton.getButtonText() != "RECORD LIVE")
        {
            recordButton.setButtonText("RECORD LIVE");
            recordButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff8b3038));
        }

        if (hadRecording)
        {
            recordingInfo.setText("GESPEICHERT: " + recordingFile.getFullPathName(), juce::dontSendNotification);
            status.setText("Live-Aufnahme gespeichert: " + recordingFile.getFileName(), juce::dontSendNotification);
        }
    }

private:
    static constexpr int trackCount = 8;
    struct MixerSnapshot
    {
        float master = 0.8f;
        std::array<float, 4> levels {};
        std::array<float, 4> pans {};
        std::array<int, trackCount> transposes {};
        std::array<int, trackCount> midiChannels {};
    };

    struct SampleData
    {
        juce::AudioBuffer<float> audio;
        double sourceSampleRate = 44100.0;
    };

    struct EnvelopeSnapshot
    {
        float attack = 0.002f;
        float decay = 0.08f;
        float sustain = 0.85f;
        float release = 0.12f;
    };

    struct DrumVoice
    {
        double phase = 0.0;
        double samplePosition = 0.0;
        const SampleData* sample = nullptr;
        double sampleStartPosition = 0.0;
        double sampleEndPosition = 0.0;
        double sampleDirection = 1.0;
        int age = 0;
        uint32_t noiseState = 0x1234567u;
        float previousNoise = 0.0f;
        float velocity = 1.0f;
        bool active = false;
    };

    juce::Label title, info, status, rackTitle, bpmLabel;
    juce::Label channelLabels[4];
    juce::Slider channelVolumes[4];
    juce::Slider panSliders[4];
    juce::TextButton muteButtons[4], soloButtons[4];
    juce::Slider pitchSliders[4];
    juce::Slider startSliders[4], endSliders[4];
    juce::TextButton sampleButtons[4];
    juce::TextButton previewButtons[4], reverseButtons[4];
    juce::ComboBox chokeGroups[4];
    juce::Label envelopeLabels[4];
    juce::Slider envelopeSliders[4];
    std::array<std::atomic<float>, 4> envelopeValues { 0.002f, 0.08f, 0.85f, 0.12f };

    juce::TextButton playButton, stopButton, metronomeButton, loadButton;
    std::atomic<bool> metronomeEnabled { false };
    std::atomic<float> metronomeLevel { 0.65f };
    juce::TextButton tapTempoButton;
    std::array<double, 4> tempoTapIntervals {};
    int tempoTapCount = 0;
    int tempoTapWrite = 0;
    double lastTempoTapMs = 0.0;
    juce::Label metronomeLevelLabel;
    juce::Slider metronomeLevelSlider;
    int metronomeVoiceRemaining = 0;
    double metronomeVoicePhase = 0.0;
    double metronomeVoiceFrequency = 1800.0;
    float metronomeVoiceAmplitude = 0.14f;
    juce::TextButton savePatternButton, loadPatternButton;
    juce::TextButton clearPatternButton, grooveButton, invertPatternButton;
    juce::TextButton copyPatternButton, pastePatternButton;
    juce::TextButton shiftLeftButton, shiftRightButton, reversePatternButton;
    juce::TextButton undoPatternButton, redoPatternButton;
    juce::ComboBox patternBankSelect;
    juce::TextButton storePatternBankButton, recallPatternBankButton;
    juce::TextButton savePatternBanksButton, loadPatternBanksButton;
    juce::ComboBox swingPresetSelect;
    juce::TextButton accentPatternButton, humanizeVelocityButton, resetVelocityButton;
    juce::TextButton snareFillButton, hiHatRollButton, kickRollButton, clapFillButton;
    juce::TextButton discoGrooveButton, boomBapButton, trapGrooveButton, ghostNotesButton,
                    arpeggiateButton, arpeggiateEighthButton, arpeggiateQuarterButton;
    juce::Label pianoGateLabel;
    juce::Slider pianoGateSlider;
    std::atomic<float> pianoNoteGate { 0.90f };
    struct PatternSnapshot
    {
        std::array<std::array<bool, 16>, 4> active {};
        std::array<std::array<float, 16>, 4> velocities {};
        std::array<float, 4> trackSwing {};
    };
    std::vector<PatternSnapshot> patternHistory;
    std::array<PatternSnapshot, 8> patternBanks {};
    std::array<bool, 8> patternBankValid {};
    int patternHistoryIndex = -1;
    MixerSnapshot mixerEditStart {};
    std::vector<MixerSnapshot> mixerUndoHistory, mixerRedoHistory;
    bool mixerEditInProgress = false;
    bool mixerHistoryActive = false;
    std::array<std::array<bool, 16>, 4> patternClipboard {};
    std::array<std::array<float, 16>, 4> patternVelocityClipboard {};
    bool patternClipboardValid = false;
    juce::Label swingLabel, stepPosition, velocityLabel;
    juce::Slider swingSlider, velocitySlider;
    std::array<juce::Slider, 4> trackSwingSliders;
    std::array<std::atomic<float>, 4> trackSwing { 0.0f, 0.0f, 0.0f, 0.0f };
    std::array<int64_t, 4> pendingTrackTriggerSample { -1, -1, -1, -1 };
    std::array<int, 4> pendingTrackTriggerStep { 0, 0, 0, 0 };
    std::array<float, 4> pendingTrackTriggerVelocity { 1.0f, 1.0f, 1.0f, 1.0f };
    std::array<std::array<std::atomic<float>, 16>, 4> stepVelocities {};
    int selectedVelocityRow = 0;
    int selectedVelocityStep = 0;
    juce::Slider bpmSlider, volume;
    juce::ComboBox sampleSelect;
    juce::TextButton wavePreviewButton;
    juce::Label fadeInLabel, fadeOutLabel;
    juce::Slider fadeInSlider, fadeOutSlider;
    juce::Label fxTitle, fxLabels[3];
    juce::Slider fxSliders[3];
    juce::TextButton limiterButton;
    juce::Label limiterLabel;
    juce::Label arrangerTitle, arrangerPlaybackLabel;
    juce::TextButton arrangerSlotButtons[8];
    juce::TextButton arrangerPlaySlotButtons[8];
    juce::TextButton arrangerRecallButtons[8];
    juce::TextButton arrangerClearButtons[8];
    juce::TextButton arrangerDuplicateButtons[8];
    juce::TextButton arrangerMoveLeftButtons[8], arrangerMoveRightButtons[8];
    juce::TextButton playSongButton, loopSongButton;
    juce::TextButton saveSongButton, loadSongButton, exportWavButton, exportSongButton;
    juce::TextButton recordButton;
    juce::Label recordingInfo;
    PlaylistGridComponent playlistGrid;
    juce::TimeSliceThread recordingThread { "MintStudio Recording Thread" };
    std::unique_ptr<juce::AudioFormatWriter::ThreadedWriter> recordingWriter;
    juce::CriticalSection recordingLock;
    std::atomic<bool> recordingActive { false };
    juce::File recordingFile;
    juce::Slider limiterSlider;
    std::atomic<bool> masterLimiterEnabled { true };
    std::atomic<float> masterLimiterCeiling { 0.90f };
    float waveZoom = 1.0f;
    float waveViewStart = 0.0f;
    int draggedWaveMarker = -1;
    int selectedWaveMarker = 0;

    juce::MidiKeyboardState midiState;
    juce::MidiKeyboardComponent keyboard;
    PianoRollComponent pianoRoll;
    MasterAutomationComponent masterAutomation;
    juce::Label automationRateLabel;
    juce::Slider automationRateSlider;
    std::atomic<float> masterAutomationRate { 1.0f };
    float automationRateSmoothed = 1.0f; // Nur im Audio-Callback verwendet
    juce::TextButton automationPresetButtons[5];
    juce::TextButton copyAutomationButton, pasteAutomationButton, automationSmoothButton, reverseAutomationButton;
    juce::TextButton rotateAutomationLeftButton, rotateAutomationRightButton;
    juce::Array<juce::var> masterAutomationClipboard;
    bool hasMasterAutomationClipboard = false;

    juce::AudioPluginFormatManager formats;
    juce::AudioFormatManager sampleFormats;
    std::vector<std::unique_ptr<SampleData>> sampleStorage;
    std::array<std::atomic<const SampleData*>, 4> samplePointers {};
    std::array<juce::String, 4> samplePaths {};
    std::array<std::atomic<bool>, 4> previewRequests {};
    std::array<std::atomic<float>, 4> pitchRatios { 1.0f, 1.0f, 1.0f, 1.0f };
    std::array<std::atomic<float>, 4> drumPan { 0.0f, 0.0f, 0.0f, 0.0f };
    std::array<std::atomic<bool>, 4> channelMute {};
    std::array<std::atomic<bool>, 4> channelSolo {};
    std::atomic<float> peakMeterLeft { 0.0f }, peakMeterRight { 0.0f };
    std::atomic<float> displayedPeakLeft { 0.0f }, displayedPeakRight { 0.0f };
    std::array<std::atomic<float>, 4> sampleStart { 0.0f, 0.0f, 0.0f, 0.0f };
    std::array<std::atomic<float>, 4> sampleEnd { 1.0f, 1.0f, 1.0f, 1.0f };
    std::array<std::atomic<float>, 4> sampleFadeIn { 0.0f, 0.0f, 0.0f, 0.0f };
    std::array<std::atomic<float>, 4> sampleFadeOut { 0.0f, 0.0f, 0.0f, 0.0f };
    std::array<std::atomic<float>, 4> channelDistortion { 0.0f, 0.0f, 0.0f, 0.0f };
    std::array<std::atomic<float>, 4> channelDelayWet { 0.0f, 0.0f, 0.0f, 0.0f };
    std::array<std::atomic<float>, 4> channelReverbWet { 0.0f, 0.0f, 0.0f, 0.0f };
    std::array<std::array<float, 48000>, 4> delayBuffers {};
    std::array<std::array<float, 32768>, 4> reverbBuffers {};
    std::array<int, 4> delayLengthSamples { 1, 1, 1, 1 };
    std::array<int, 4> reverbLengthSamples { 1, 1, 1, 1 };
    std::array<int, 4> delayWritePositions {};
    std::array<int, 4> reverbWritePositions {};
    std::array<std::atomic<bool>, 4> reverseSample {};
    std::array<std::atomic<int>, 4> chokeGroup {};
    // Ausschließlich vom Audio-Thread verwendet; Kapazität wird in
    // prepareToPlay vorab reserviert.
    juce::MidiBuffer midiBuffer;
    std::unique_ptr<juce::AudioPluginInstance> plugin;
    std::unique_ptr<PluginWindow> pluginWindow;
    juce::CriticalSection pluginLock;

    juce::LookAndFeel_V4 lookAndFeel;

    struct SlotSoundState
    {
        std::array<float, 4> volumes { 0.8f, 0.8f, 0.8f, 0.8f };
        std::array<float, 4> pans {};
        std::array<bool, 4> mutes {};
        std::array<bool, 4> solos {};
        std::array<float, 4> distortion {};
        std::array<float, 4> delayWet {};
        std::array<float, 4> reverbWet {};
        std::array<juce::String, 4> sampleFiles {};
        std::array<float, 4> pitch {};
        std::array<float, 4> starts { 0.0f, 0.0f, 0.0f, 0.0f };
        std::array<float, 4> ends { 1.0f, 1.0f, 1.0f, 1.0f };
        std::array<bool, 4> reverse {};
        std::array<int, 4> choke {};
        std::array<float, 4> fadeIn {};
        std::array<float, 4> fadeOut {};
        std::array<float, 4> envelope { 0.002f, 0.08f, 0.85f, 0.12f };
        float masterGain = 0.8f;
        bool limiterEnabled = true;
        float limiterCeiling = 0.9f;
        bool valid = false;
    };

    struct ArrangerSnapshot
    {
        std::array<std::array<std::array<bool, 16>, 4>, 8> patterns {};
        std::array<bool, 8> stored {};
        std::array<double, 8> bpms {};
        std::array<float, 8> swings {};
        std::array<SlotSoundState, 8> sounds {};
    };

    ArrangerSnapshot captureArrangerSnapshot() const
    {
        ArrangerSnapshot snapshot;
        for (int slot = 0; slot < 8; ++slot)
        {
            const auto si = (size_t)slot;
            snapshot.stored[si] = arrangerSlotStored[si].load();
            snapshot.bpms[si] = arrangerBpms[si].load();
            snapshot.swings[si] = arrangerSwings[si].load();
            snapshot.sounds[si] = arrangerSoundStates[si];
            for (int row = 0; row < 4; ++row)
                for (int step = 0; step < 16; ++step)
                    snapshot.patterns[si][(size_t)row][(size_t)step] =
                        arrangerPatterns[si][(size_t)row][(size_t)step].load();
        }
        return snapshot;
    }

    void restoreArrangerSnapshot(const ArrangerSnapshot& snapshot)
    {
        for (int slot = 0; slot < 8; ++slot)
        {
            const auto si = (size_t)slot;
            arrangerSlotStored[si].store(snapshot.stored[si]);
            arrangerBpms[si].store(juce::jlimit(30.0, 300.0, snapshot.bpms[si]));
            arrangerSwings[si].store(juce::jlimit(0.0f, 0.49f, snapshot.swings[si]));
            arrangerSoundStates[si] = snapshot.sounds[si];
            for (int row = 0; row < 4; ++row)
                for (int step = 0; step < 16; ++step)
                    arrangerPatterns[si][(size_t)row][(size_t)step].store(
                        snapshot.patterns[si][(size_t)row][(size_t)step]);
            arrangerSlotButtons[slot].setButtonText(snapshot.stored[si]
                ? "SLOT " + juce::String(slot + 1) + " ✓"
                : "STORE " + juce::String(slot + 1));
        }
        repaint();
    }

    void recordArrangerUndoState()
    {
        // Ein neuer Arranger-Schritt übernimmt den globalen Undo-Kontext.
        mixerHistoryActive = false;
        arrangerHistoryActive = true;
        arrangerUndoHistory.push_back(captureArrangerSnapshot());
        if (arrangerUndoHistory.size() > 64)
            arrangerUndoHistory.erase(arrangerUndoHistory.begin());
        arrangerRedoHistory.clear();
    }

    bool undoArranger()
    {
        if (arrangerUndoHistory.empty()) return false;
        arrangerRedoHistory.push_back(captureArrangerSnapshot());
        restoreArrangerSnapshot(arrangerUndoHistory.back());
        arrangerUndoHistory.pop_back();
        mixerHistoryActive = false;
        arrangerHistoryActive = true;
        status.setText("Arranger-Slot-Bearbeitung rückgängig gemacht", juce::dontSendNotification);
        return true;
    }

    bool redoArranger()
    {
        if (arrangerRedoHistory.empty()) return false;
        arrangerUndoHistory.push_back(captureArrangerSnapshot());
        if (arrangerUndoHistory.size() > 64)
            arrangerUndoHistory.erase(arrangerUndoHistory.begin());
        restoreArrangerSnapshot(arrangerRedoHistory.back());
        arrangerRedoHistory.pop_back();
        mixerHistoryActive = false;
        arrangerHistoryActive = true;
        status.setText("Arranger-Slot-Bearbeitung wiederhergestellt", juce::dontSendNotification);
        return true;
    }

    std::array<std::array<std::atomic<bool>, 16>, 4> steps;
    std::array<std::array<std::array<std::atomic<bool>, 16>, 4>, 8> arrangerPatterns;
    std::array<std::atomic<bool>, 8> arrangerSlotStored {};
    std::array<std::atomic<double>, 8> arrangerBpms {};
    std::array<std::atomic<float>, 8> arrangerSwings {};
    std::array<SlotSoundState, 8> arrangerSoundStates {};
    std::vector<ArrangerSnapshot> arrangerUndoHistory, arrangerRedoHistory;
    bool arrangerHistoryActive = false;
    std::atomic<bool> arrangerEnabled { false };
    std::atomic<bool> arrangerLoop { false };
    std::atomic<bool> arrangerSingleSlotPlayback { false };
    std::atomic<bool> playlistPlayback { false };
    std::atomic<int> playlistPlaybackBar { 0 };
    std::atomic<bool> playlistSilenceBar { false };
    std::array<std::array<std::atomic<bool>, PlaylistGridComponent::barCount>,
        PlaylistGridComponent::trackCount> playlistRuntimeClips {};
    std::array<std::atomic<float>, PlaylistGridComponent::trackCount> playlistRuntimeLaneGain {};
    std::array<std::atomic<int>, PlaylistGridComponent::trackCount> playlistRuntimeLaneProgram {};
    std::array<std::atomic<int>, PlaylistGridComponent::trackCount> playlistRuntimeLanePan {};
    std::array<std::atomic<int>, PlaylistGridComponent::trackCount> playlistRuntimeLaneTranspose {};
    std::array<std::atomic<int>, PlaylistGridComponent::trackCount> playlistRuntimeLaneMidiChannel {};
    std::array<std::atomic<bool>, PlaylistGridComponent::trackCount> playlistRuntimeLaneAudible {};
    std::array<std::atomic<bool>, PlaylistGridComponent::trackCount> playlistRuntimeLaneStopRequested {};
    std::array<std::array<int, 4>, PlaylistGridComponent::trackCount> playlistPendingNotePitch {};
    std::array<std::array<int, 4>, PlaylistGridComponent::trackCount> playlistPendingNoteOffChannel {};
    std::atomic<int> arrangerPosition { -1 };
    std::atomic<int> pendingSlotSoundApply { -1 };
    std::unique_ptr<juce::TextButton> stepButtons[4][16];

    const int drumNotes[4] { 36, 39, 42, 38 };

    std::array<int64_t, 24> pianoPendingNoteOff { -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
    std::array<int64_t, 4> pendingNoteOff {
        -1, -1, -1, -1
    };
    std::array<std::array<int64_t, 4>, PlaylistGridComponent::trackCount> playlistPendingNoteOff {};

    std::atomic<bool> playing { false };
    std::atomic<bool> resetSequence { true };
    std::atomic<double> bpm { 140.0 };
    std::atomic<float> swing { 0.0f };
    std::atomic<int> playheadStep { 0 };
    std::atomic<float> gain { 0.8f };
    std::array<std::atomic<float>, 4> drumGain {
        0.8f, 0.8f, 0.8f, 0.8f
    };
    std::atomic<int64_t> audioClock { 0 };

    double sampleRate = 44100.0;
    int blockSize = 512;
    std::array<DrumVoice, 4> drumVoices;

    int currentStep = 0;
    int64_t nextStepSample = 0;

    void triggerDrum(int row, float velocity = 1.0f)
    {
        if (row < 0 || row >= (int)drumVoices.size())
            return;

        const int group = chokeGroup[(size_t)row].load();
        if (group > 0)
            for (int other = 0; other < 4; ++other)
                if (other != row && chokeGroup[(size_t)other].load() == group)
                    drumVoices[(size_t)other].active = false;

        auto& voice = drumVoices[(size_t)row];
        voice.phase = 0.0;
        voice.sample = samplePointers[(size_t)row].load();
        voice.age = 0;
        voice.previousNoise = 0.0f;
        voice.velocity = juce::jlimit(0.0f, 1.0f, velocity);
        voice.noiseState = 0x1234567u + (uint32_t)(row * 7919);
        voice.active = true;
        voice.sampleDirection = reverseSample[(size_t)row].load() ? -1.0 : 1.0;
        if (voice.sample != nullptr)
        {
            const int length = voice.sample->audio.getNumSamples();
            const double start = sampleStart[(size_t)row].load();
            const double end = sampleEnd[(size_t)row].load();
            voice.sampleStartPosition = juce::jlimit(0.0, (double)juce::jmax(0, length - 1),
                                                     start * (double)length);
            voice.sampleEndPosition = juce::jlimit(1.0, (double)juce::jmax(1, length),
                                                   end * (double)length);
            voice.samplePosition = voice.sampleDirection > 0.0
                ? voice.sampleStartPosition : voice.sampleEndPosition - 1.0;
        }
        else
        {
            voice.sampleStartPosition = 0.0;
            voice.sampleEndPosition = 0.0;
            voice.samplePosition = 0.0;
            voice.sampleDirection = 1.0;
        }
    }

    float nextNoise(DrumVoice& voice)
    {
        // Kleiner xorshift-Generator, vollständig ohne Heap-Allokation.
        voice.noiseState ^= voice.noiseState << 13;
        voice.noiseState ^= voice.noiseState >> 17;
        voice.noiseState ^= voice.noiseState << 5;
        return (float)((int32_t)voice.noiseState) / 2147483648.0f;
    }

    float renderDrumSample(int row, const EnvelopeSnapshot* blockEnvelope = nullptr)
    {
        auto& voice = drumVoices[(size_t)row];
        if (!voice.active || sampleRate <= 0.0)
            return 0.0f;

        if (voice.sample != nullptr)
        {
            const auto& audio = voice.sample->audio;
            const int length = audio.getNumSamples();
            const bool reachedEnd = voice.sampleDirection > 0.0
                ? voice.samplePosition >= voice.sampleEndPosition
                : voice.samplePosition < voice.sampleStartPosition;

            if (reachedEnd)
            {
                voice.active = false;
                return 0.0f;
            }

            const int index = juce::jlimit(0, length - 1, (int)voice.samplePosition);
            const int next = juce::jlimit(0, length - 1, index + 1);
            const float fraction = (float)(voice.samplePosition - (double)index);
            float value = 0.0f;
            for (int channel = 0; channel < audio.getNumChannels(); ++channel)
            {
                const float a = audio.getSample(channel, index);
                const float b = audio.getSample(channel, next);
                value += a + (b - a) * fraction;
            }
            value /= (float)juce::jmax(1, audio.getNumChannels());

            const float attack = blockEnvelope != nullptr
                ? blockEnvelope->attack : envelopeValues[0].load();
            const float decay = blockEnvelope != nullptr
                ? blockEnvelope->decay : envelopeValues[1].load();
            const float sustain = blockEnvelope != nullptr
                ? blockEnvelope->sustain : envelopeValues[2].load();
            const float release = blockEnvelope != nullptr
                ? blockEnvelope->release : envelopeValues[3].load();
            const float time = (float)voice.age / (float)sampleRate;
            float envelope = 1.0f;
            if (attack > 0.0f && time < attack)
                envelope = time / attack;
            else if (decay > 0.0f && time < attack + decay)
                envelope = 1.0f - (1.0f - sustain) * ((time - attack) / decay);
            else
                envelope = sustain;

            const double playbackStep = (voice.sample->sourceSampleRate / sampleRate)
                                         * pitchRatios[(size_t)row].load();
            const double remainingSourceSamples = voice.sampleDirection > 0.0
                ? voice.sampleEndPosition - voice.samplePosition
                : voice.samplePosition - voice.sampleStartPosition;
            const double remainingOutputSeconds = juce::jmax(0.0, remainingSourceSamples / playbackStep / sampleRate);
            const float releaseFade = release > 0.0f && remainingOutputSeconds < release
                ? (float)(remainingOutputSeconds / release) : 1.0f;
            const float customFadeIn = sampleFadeIn[(size_t)row].load();
            const float customFadeOut = sampleFadeOut[(size_t)row].load();
            const float fadeInGain = customFadeIn > 0.0f
                ? juce::jlimit(0.0f, 1.0f, time / customFadeIn) : 1.0f;
            const float fadeOutGain = customFadeOut > 0.0f && remainingOutputSeconds < customFadeOut
                ? juce::jlimit(0.0f, 1.0f, (float)(remainingOutputSeconds / customFadeOut)) : 1.0f;

            voice.samplePosition += voice.sampleDirection * playbackStep;
            ++voice.age;
            return value * envelope * releaseFade * fadeInGain * fadeOutGain * voice.velocity;
        }

        const double time = (double)voice.age / sampleRate;
        const float noise = nextNoise(voice);
        float out = 0.0f;

        switch (row)
        {
            case 0: // Kick: kurzer Pitch-Drop einer Sinuswelle
            {
                const double frequency = (48.0 + 115.0 * std::exp(-time / 0.028))
                                         * pitchRatios[(size_t)row].load();
                voice.phase += juce::MathConstants<double>::twoPi
                               * frequency / sampleRate;
                const float envelope = (float)std::exp(-time / 0.22);
                out = (float)std::sin(voice.phase) * envelope * 0.90f;
                if (time > 0.75) voice.active = false;
                break;
            }
            case 1: // Clap: breitbandiges Rauschen mit kurzem Mehrfach-Impuls
            {
                const float burst = time < 0.055 ? 0.82f : 0.34f;
                out = noise * (float)std::exp(-time / 0.16) * burst * 0.62f;
                if (time > 0.42) voice.active = false;
                break;
            }
            case 2: // Hi-Hat: hochfrequentes Rauschen
            {
                const float highPass = noise - voice.previousNoise;
                voice.previousNoise = noise;
                out = highPass * (float)std::exp(-time / 0.038) * 0.30f;
                if (time > 0.16) voice.active = false;
                break;
            }
            case 3: // Snare: Rauschen plus ein leiser Resonanzton
            {
                voice.phase += juce::MathConstants<double>::twoPi
                               * (185.0 * pitchRatios[(size_t)row].load()) / sampleRate;
                const float envelope = (float)std::exp(-time / 0.14);
                out = (noise * 0.68f
                       + (float)std::sin(voice.phase) * 0.22f)
                      * envelope;
                if (time > 0.38) voice.active = false;
                break;
            }
            default:
                voice.active = false;
                break;
        }

        ++voice.age;
        return out * voice.velocity;
    }

    PatternSnapshot capturePatternSnapshot() const
    {
        PatternSnapshot snapshot;
        for (int row = 0; row < 4; ++row)
        {
            snapshot.trackSwing[(size_t)row] = trackSwing[(size_t)row].load();
            for (int col = 0; col < 16; ++col)
            {
                snapshot.active[(size_t)row][(size_t)col] = steps[row][col].load();
                snapshot.velocities[(size_t)row][(size_t)col] =
                    stepVelocities[(size_t)row][(size_t)col].load();
            }
        }
        return snapshot;
    }

    void restorePatternSnapshot(const PatternSnapshot& snapshot)
    {
        for (int row = 0; row < 4; ++row)
        {
            const float rowSwing = juce::jlimit(0.0f, 0.45f,
                snapshot.trackSwing[(size_t)row]);
            trackSwing[(size_t)row].store(rowSwing);
            trackSwingSliders[(size_t)row].setValue(rowSwing, juce::dontSendNotification);
            for (int col = 0; col < 16; ++col)
            {
                const bool active = snapshot.active[(size_t)row][(size_t)col];
                steps[row][col].store(active);
                stepVelocities[(size_t)row][(size_t)col].store(
                    snapshot.velocities[(size_t)row][(size_t)col]);
                if (stepButtons[row][col] != nullptr)
                    stepButtons[row][col]->setToggleState(active,
                                                          juce::dontSendNotification);
            }
        }
        velocitySlider.setValue(
            stepVelocities[(size_t)selectedVelocityRow][(size_t)selectedVelocityStep].load() * 127.0f,
            juce::dontSendNotification);
        updateVelocityLabel();
    }

    MixerSnapshot captureMixerSnapshot() const
    {
        MixerSnapshot snapshot;
        snapshot.master = gain.load();
        for (int i = 0; i < 4; ++i)
        {
            snapshot.levels[(size_t)i] = drumGain[(size_t)i].load();
            snapshot.pans[(size_t)i] = drumPan[(size_t)i].load();
        }
        return snapshot;
    }

    void restoreMixerSnapshot(const MixerSnapshot& snapshot)
    {
        gain.store(juce::jlimit(0.0f, 1.0f, snapshot.master));
        volume.setValue(snapshot.master, juce::dontSendNotification);
        for (int i = 0; i < 4; ++i)
        {
            drumGain[(size_t)i].store(juce::jlimit(0.0f, 1.0f, snapshot.levels[(size_t)i]));
            drumPan[(size_t)i].store(juce::jlimit(-1.0f, 1.0f, snapshot.pans[(size_t)i]));
            channelVolumes[i].setValue(snapshot.levels[(size_t)i], juce::dontSendNotification);
            panSliders[i].setValue(snapshot.pans[(size_t)i], juce::dontSendNotification);
        }
    }

    void beginMixerEdit()
    {
        mixerEditStart = captureMixerSnapshot();
        mixerEditInProgress = true;
    }

    void finishMixerEdit()
    {
        if (!mixerEditInProgress) return;
        const auto after = captureMixerSnapshot();
        const auto& before = mixerEditStart;
        if (before.master != after.master || before.levels != after.levels || before.pans != after.pans)
        {
            mixerUndoHistory.push_back(before);
            if (mixerUndoHistory.size() > 64) mixerUndoHistory.erase(mixerUndoHistory.begin());
            mixerRedoHistory.clear();
            arrangerHistoryActive = false;
            mixerHistoryActive = true;
        }
        mixerEditInProgress = false;
    }

    bool undoMixer()
    {
        if (mixerUndoHistory.empty()) return false;
        mixerRedoHistory.push_back(captureMixerSnapshot());
        restoreMixerSnapshot(mixerUndoHistory.back());
        mixerUndoHistory.pop_back();
        arrangerHistoryActive = false;
        mixerHistoryActive = true;
        return true;
    }

    bool redoMixer()
    {
        if (mixerRedoHistory.empty()) return false;
        mixerUndoHistory.push_back(captureMixerSnapshot());
        restoreMixerSnapshot(mixerRedoHistory.back());
        mixerRedoHistory.pop_back();
        arrangerHistoryActive = false;
        mixerHistoryActive = true;
        return true;
    }

    void initialisePatternHistory()
    {
        patternHistory.clear();
        patternHistory.push_back(capturePatternSnapshot());
        patternHistoryIndex = 0;
    }

    void commitPatternHistory()
    {
        const auto snapshot = capturePatternSnapshot();
        if (patternHistoryIndex >= 0
            && patternHistoryIndex < (int)patternHistory.size())
        {
            const auto& current = patternHistory[(size_t)patternHistoryIndex];
            if (current.active == snapshot.active
                && current.velocities == snapshot.velocities
                && current.trackSwing == snapshot.trackSwing)
                return;
            patternHistory.erase(patternHistory.begin() + patternHistoryIndex + 1,
                                 patternHistory.end());
        }
        patternHistory.push_back(snapshot);
        patternHistoryIndex = (int)patternHistory.size() - 1;
        // Der zuletzt bearbeitete Bereich bestimmt den globalen Undo-Kontext.
        arrangerHistoryActive = false;
        mixerHistoryActive = false;
        if (patternHistory.size() > 100)
        {
            patternHistory.erase(patternHistory.begin());
            --patternHistoryIndex;
        }
    }

    void undoPattern()
    {
        if (patternHistoryIndex <= 0)
        {
            status.setText("Nichts zum Rückgängigmachen", juce::dontSendNotification);
            return;
        }
        --patternHistoryIndex;
        arrangerHistoryActive = false;
        mixerHistoryActive = false;
        restorePatternSnapshot(patternHistory[(size_t)patternHistoryIndex]);
        status.setText("Pattern-Änderung rückgängig gemacht", juce::dontSendNotification);
    }

    void redoPattern()
    {
        if (patternHistoryIndex < 0
            || patternHistoryIndex + 1 >= (int)patternHistory.size())
        {
            status.setText("Nichts zum Wiederherstellen", juce::dontSendNotification);
            return;
        }
        ++patternHistoryIndex;
        arrangerHistoryActive = false;
        mixerHistoryActive = false;
        restorePatternSnapshot(patternHistory[(size_t)patternHistoryIndex]);
        status.setText("Pattern-Änderung wiederhergestellt", juce::dontSendNotification);
    }

    void updateVelocityLabel()
    {
        velocityLabel.setText("VEL " + juce::String((int)std::round(
            stepVelocities[(size_t)selectedVelocityRow][(size_t)selectedVelocityStep].load() * 127.0f)),
            juce::dontSendNotification);
    }

    void setStep(int row, int col, bool enabled)
    {
        steps[row][col].store(enabled);

        if (stepButtons[row][col])
            stepButtons[row][col]->setToggleState(
                enabled, juce::dontSendNotification);
    }


    void exportCurrentPatternWav()
    {
        if (plugin)
        {
            status.setText("WAV-Export nutzt die interne Drum-Engine; VST3 wird nicht gerendert",
                           juce::dontSendNotification);
        }

        auto chooser = std::make_shared<juce::FileChooser>(
            "MintStudio – Pattern als WAV exportieren",
            juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                .getChildFile("MintStudio_Pattern.wav"),
            "*.wav");

        chooser->launchAsync(juce::FileBrowserComponent::saveMode
                             | juce::FileBrowserComponent::canSelectFiles
                             | juce::FileBrowserComponent::warnAboutOverwriting,
            [this, chooser](const juce::FileChooser& fc)
            {
                auto file = fc.getResult();
                if (file == juce::File()) return;
                if (file.getFileExtension().isEmpty())
                    file = file.withFileExtension(".wav");

                constexpr double exportRate = 44100.0;
                // Export-Effektlaengen einmal berechnen statt fuer jedes Sample.
                std::array<int, 4> exportDelayLengthSamples {};
                std::array<int, 4> exportReverbLengthSamples {};
                for (int row = 0; row < 4; ++row)
                {
                    const size_t index = (size_t)row;
                    exportDelayLengthSamples[index] = juce::jlimit(1,
                        (int)delayBuffers[index].size() - 1,
                        (int)(exportRate * 0.180));
                    exportReverbLengthSamples[index] = juce::jlimit(1,
                        (int)reverbBuffers[index].size() - 1,
                        (int)(exportRate * 0.079));
                }
                constexpr int bars = 4;
                const double stepLength = exportRate * 60.0 / bpm.load() / 4.0;
                const double swingAmount = (double)swing.load();
                double patternDuration = 0.0;
                for (int step = 0; step < 16 * bars; ++step)
                    patternDuration += stepLength * ((step % 2 == 0)
                        ? (1.0 + swingAmount) : (1.0 - swingAmount));
                const int tailSamples = (int)(exportRate * 2.0);
                const int totalSamples = (int)std::ceil(patternDuration) + tailSamples;

                // Export läuft offline und verwendet dieselbe interne Drum-Stimme
                // und dieselben Kanal-Effekte wie die Echtzeit-Wiedergabe.
                const bool wasPlaying = playing.exchange(false);
                arrangerEnabled.store(false);
                // Audio-Callback kurz anhalten, damit Offline-Rendering keine
                // gemeinsam genutzten Stimmen oder Sample-Rate parallel verändert.
                shutdownAudio();
                const double oldSampleRate = sampleRate;
                const auto oldVoices = drumVoices;
                sampleRate = exportRate;
                for (auto& voice : drumVoices) voice.active = false;
                for (auto& buffer : delayBuffers) buffer.fill(0.0f);
                for (auto& buffer : reverbBuffers) buffer.fill(0.0f);
                delayWritePositions.fill(0);
                reverbWritePositions.fill(0);

                juce::AudioBuffer<float> rendered(2, totalSamples);
                rendered.clear();
                const float ceiling = juce::jlimit(0.10f, 1.0f, masterLimiterCeiling.load());
                int step = 0;
                double nextTrigger = 0.0;
                std::array<double, 4> pendingTrackTrigger {};
                std::array<float, 4> pendingTrackVelocity {};
                pendingTrackTrigger.fill(-1.0);
                int exportClickRemaining = 0;
                double exportClickPhase = 0.0;
                double exportClickFrequency = 1800.0;
                const int exportClickLength = juce::jmax(1, (int)(exportRate * 0.035));
                const bool exportMetronome = metronomeEnabled.load();
                const auto audible = [&] (int row) { return isChannelAudible(row); };
                std::array<bool, 4> channelAudible {};
                for (int row = 0; row < 4; ++row)
                    channelAudible[(size_t)row] = audible(row);

                for (int sample = 0; sample < totalSamples; ++sample)
                {
                    while (step < 16 * bars && (double)sample >= nextTrigger)
                    {
                        const int patternStep = step % 16;
                        if (exportMetronome && (patternStep % 4) == 0)
                        {
                            exportClickRemaining = exportClickLength;
                            exportClickPhase = 0.0;
                            exportClickFrequency = patternStep == 0 ? 1800.0 : 1200.0;
                        }
                        for (int row = 0; row < 4; ++row)
                        {
                            if (!steps[row][patternStep].load() || !channelAudible[(size_t)row])
                                continue;
                            const double trackDelay = (patternStep % 2 == 1)
                                ? (double)trackSwing[(size_t)row].load() * stepLength : 0.0;
                            if (trackDelay <= 0.0)
                                triggerDrum(row, stepVelocities[(size_t)row][(size_t)patternStep].load());
                            else
                            {
                                pendingTrackTrigger[(size_t)row] = nextTrigger + trackDelay;
                                pendingTrackVelocity[(size_t)row] =
                                    stepVelocities[(size_t)row][(size_t)patternStep].load();
                            }
                        }
                        const double factor = (step % 2 == 0)
                            ? (1.0 + swingAmount) : (1.0 - swingAmount);
                        nextTrigger += stepLength * factor;
                        ++step;
                    }
                    for (int row = 0; row < 4; ++row)
                    {
                        if (pendingTrackTrigger[(size_t)row] >= 0.0
                            && (double)sample >= pendingTrackTrigger[(size_t)row])
                        {
                            triggerDrum(row, pendingTrackVelocity[(size_t)row]);
                            pendingTrackTrigger[(size_t)row] = -1.0;
                        }
                    }

                    float left = 0.0f, right = 0.0f;
                    for (int row = 0; row < 4; ++row)
                    {
                        float value = renderDrumSample(row) * drumGain[(size_t)row].load();
                        const float drive = channelDistortion[(size_t)row].load();
                        if (drive > 0.0001f)
                        {
                            const float amount = 1.0f + drive * 19.0f;
                            value = std::tanh(value * amount) / std::tanh(amount);
                        }

                        auto& delay = delayBuffers[(size_t)row];
                        int dw = delayWritePositions[(size_t)row];
                        const int delaySamples = exportDelayLengthSamples[(size_t)row];
                        const int dr = (dw + (int)delay.size() - delaySamples) % (int)delay.size();
                        const float delayed = delay[(size_t)dr];
                        delay[(size_t)dw] = value + delayed * 0.28f;
                        delayWritePositions[(size_t)row] = (dw + 1) % (int)delay.size();
                        const float delayWet = channelDelayWet[(size_t)row].load();
                        value = value * (1.0f - delayWet) + delayed * delayWet;

                        auto& reverb = reverbBuffers[(size_t)row];
                        int rw = reverbWritePositions[(size_t)row];
                        const int reverbSamples = exportReverbLengthSamples[(size_t)row];
                        const int rr = (rw + (int)reverb.size() - reverbSamples) % (int)reverb.size();
                        const float reverberated = reverb[(size_t)rr];
                        reverb[(size_t)rw] = value + reverberated * 0.66f;
                        reverbWritePositions[(size_t)row] = (rw + 1) % (int)reverb.size();
                        const float reverbWet = channelReverbWet[(size_t)row].load();
                        value = value * (1.0f - reverbWet) + reverberated * reverbWet;

                        if (!channelAudible[(size_t)row]) continue;
                        const float pan = juce::jlimit(-1.0f, 1.0f, drumPan[(size_t)row].load());
                        const float angle = (pan + 1.0f) * juce::MathConstants<float>::pi * 0.25f;
                        left += value * std::cos(angle);
                        right += value * std::sin(angle);
                    }
                    if (exportClickRemaining > 0 && exportRate > 0.0)
                    {
                        const float env = (float)exportClickRemaining / (float)exportClickLength;
                        const float click = (float)std::sin(exportClickPhase) * env * 0.14f * metronomeLevel.load();
                        exportClickPhase += juce::MathConstants<double>::twoPi
                                          * exportClickFrequency / exportRate;
                        --exportClickRemaining;
                        left += click;
                        right += click;
                    }
                    left *= gain.load();
                    right *= gain.load();
                    if (masterLimiterEnabled.load())
                    {
                        left = ceiling * std::tanh(left / ceiling);
                        right = ceiling * std::tanh(right / ceiling);
                    }
                    rendered.setSample(0, sample, left);
                    rendered.setSample(1, sample, right);
                }

                drumVoices = oldVoices;
                sampleRate = oldSampleRate;
                setAudioChannels(0, 2);
                for (auto& buffer : delayBuffers) buffer.fill(0.0f);
                for (auto& buffer : reverbBuffers) buffer.fill(0.0f);
                delayWritePositions.fill(0);
                reverbWritePositions.fill(0);
                if (wasPlaying)
                {
                    resetSequence.store(true);
                    playing.store(true);
                }

                juce::WavAudioFormat wav;
                std::unique_ptr<juce::FileOutputStream> stream(file.createOutputStream());
                if (stream == nullptr)
                {
                    status.setText("WAV-Datei konnte nicht angelegt werden", juce::dontSendNotification);
                    return;
                }
                auto writer = std::unique_ptr<juce::AudioFormatWriter>(
                    wav.createWriterFor(stream.get(), exportRate, 2, 24, {}, 0));
                if (writer == nullptr)
                {
                    status.setText("WAV-Encoder konnte nicht gestartet werden", juce::dontSendNotification);
                    return;
                }
                stream.release(); // Writer übernimmt den Stream.
                const bool written = writer->writeFromAudioSampleBuffer(rendered, 0, totalSamples);
                writer.reset();
                status.setText(written
                    ? "WAV exportiert: " + file.getFileName() + " (4 Takte, 44,1 kHz)"
                    : "Fehler beim Schreiben der WAV-Datei",
                    juce::dontSendNotification);
            });
    }

    void exportArrangerSongWav()
    {
        std::array<int, 8> slots {};
        int slotCount = 0;
        for (int slot = 0; slot < 8; ++slot)
            if (arrangerSlotStored[(size_t)slot].load()) slots[(size_t)slotCount++] = slot;
        if (slotCount == 0)
        {
            status.setText("Song-Export: Bitte zuerst Arranger-Slots speichern", juce::dontSendNotification);
            return;
        }

        auto chooser = std::make_shared<juce::FileChooser>(
            "MintStudio – kompletten Song als WAV exportieren",
            juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                .getChildFile("MintStudio_Song.wav"), "*.wav");
        chooser->launchAsync(juce::FileBrowserComponent::saveMode
                             | juce::FileBrowserComponent::canSelectFiles
                             | juce::FileBrowserComponent::warnAboutOverwriting,
            [this, chooser, slots, slotCount](const juce::FileChooser& fc)
            {
                auto file = fc.getResult();
                if (file == juce::File()) return;
                if (file.getFileExtension().isEmpty()) file = file.withFileExtension(".wav");

                constexpr double rate = 44100.0;
                constexpr int barsPerSlot = 1;
                const int64_t oldClock = audioClock.load();
                const bool wasPlaying = playing.exchange(false);
                arrangerEnabled.store(false);
                shutdownAudio();
                const double oldRate = sampleRate;
                const auto oldVoices = drumVoices;
                const int oldStep = currentStep;
                const int64_t oldNext = nextStepSample;
                sampleRate = rate;
                for (auto& voice : drumVoices) voice.active = false;
                for (auto& b : delayBuffers) b.fill(0.0f);
                for (auto& b : reverbBuffers) b.fill(0.0f);
                delayWritePositions.fill(0); reverbWritePositions.fill(0);

                juce::AudioBuffer<float> output(2, 0);
                for (int si = 0; si < slotCount; ++si)
                {
                    const int slot = slots[(size_t)si];
                    loadArrangerSlotIntoSteps(slot);
                    applySlotSoundState(slot);
                    const double slotBpm = juce::jlimit(30.0, 300.0, arrangerBpms[(size_t)slot].load());
                    const double slotSwing = juce::jlimit(0.0, 0.49, (double)arrangerSwings[(size_t)slot].load());
                    bpm.store(slotBpm); swing.store((float)slotSwing);
                    const double stepLength = rate * 60.0 / slotBpm / 4.0;
                    double duration = 0.0;
                    for (int st = 0; st < 16 * barsPerSlot; ++st)
                        duration += stepLength * ((st % 2 == 0) ? (1.0 + slotSwing) : (1.0 - slotSwing));
                    const int tail = si == slotCount - 1 ? (int)(rate * 2.0) : 0;
                    const int count = (int)std::ceil(duration) + tail;
                    const int base = output.getNumSamples();
                    output.setSize(2, base + count, true, true, true);
                    for (auto& voice : drumVoices) voice.active = false;
                    for (auto& b : delayBuffers) b.fill(0.0f);
                    for (auto& b : reverbBuffers) b.fill(0.0f);
                    delayWritePositions.fill(0); reverbWritePositions.fill(0);
                    std::array<bool, 4> audible {};
                    for (int row = 0; row < 4; ++row)
                        audible[(size_t)row] = isChannelAudible(row);
                    int step = 0; double nextTrigger = 0.0;
                    std::array<double, 4> pendingTrackTrigger {};
                    pendingTrackTrigger.fill(-1.0);
                    int slotClickRemaining = 0;
                    double slotClickPhase = 0.0;
                    double slotClickFrequency = 1800.0;
                    const int slotClickLength = juce::jmax(1, (int)(rate * 0.035));
                    const bool exportMetronome = metronomeEnabled.load();
                    for (int n = 0; n < count; ++n)
                    {
                        while (step < 16 * barsPerSlot && (double)n >= nextTrigger)
                        {
                            const int patternStep = step % 16;
                            if (exportMetronome && (patternStep % 4) == 0)
                            {
                                slotClickRemaining = slotClickLength;
                                slotClickPhase = 0.0;
                                slotClickFrequency = patternStep == 0 ? 1800.0 : 1200.0;
                            }
                            for (int row = 0; row < 4; ++row)
                            {
                                if (!arrangerPatterns[(size_t)slot][(size_t)row][(size_t)patternStep].load()
                                    || !audible[(size_t)row])
                                    continue;
                                const double trackDelay = (patternStep % 2 == 1)
                                    ? (double)trackSwing[(size_t)row].load() * stepLength : 0.0;
                                if (trackDelay <= 0.0)
                                    triggerDrum(row);
                                else
                                {
                                    pendingTrackTrigger[(size_t)row] = nextTrigger + trackDelay;
                                }
                            }
                            nextTrigger += stepLength * ((step % 2 == 0) ? (1.0 + slotSwing) : (1.0 - slotSwing));
                            ++step;
                        }
                        for (int row = 0; row < 4; ++row)
                        {
                            if (pendingTrackTrigger[(size_t)row] >= 0.0
                                && (double)n >= pendingTrackTrigger[(size_t)row])
                            {
                                triggerDrum(row);
                                pendingTrackTrigger[(size_t)row] = -1.0;
                            }
                        }
                        float left = 0.0f, right = 0.0f;
                        for (int row = 0; row < 4; ++row)
                        {
                            float v = renderDrumSample(row) * drumGain[(size_t)row].load();
                            const float drive = channelDistortion[(size_t)row].load();
                            if (drive > 0.0001f) { const float a = 1.0f + drive * 19.0f; v = std::tanh(v * a) / std::tanh(a); }
                            auto& db = delayBuffers[(size_t)row]; int dw = delayWritePositions[(size_t)row];
                            const int ds = juce::jlimit(1, (int)db.size()-1, (int)(rate * 0.180));
                            const float delayed = db[(size_t)((dw + (int)db.size() - ds) % (int)db.size())];
                            db[(size_t)dw] = v + delayed * 0.28f; delayWritePositions[(size_t)row] = (dw+1)%(int)db.size();
                            const float wetD = channelDelayWet[(size_t)row].load(); v = v*(1.0f-wetD) + delayed*wetD;
                            auto& rb = reverbBuffers[(size_t)row]; int rw = reverbWritePositions[(size_t)row];
                            const int rs = juce::jlimit(1, (int)rb.size()-1, (int)(rate * 0.079));
                            const float rev = rb[(size_t)((rw + (int)rb.size() - rs) % (int)rb.size())];
                            rb[(size_t)rw] = v + rev*0.66f; reverbWritePositions[(size_t)row] = (rw+1)%(int)rb.size();
                            const float wetR = channelReverbWet[(size_t)row].load(); v = v*(1.0f-wetR) + rev*wetR;
                            if (!audible[(size_t)row]) continue;
                            const float pan = juce::jlimit(-1.0f, 1.0f, drumPan[(size_t)row].load());
                            const float angle = (pan+1.0f)*juce::MathConstants<float>::pi*0.25f;
                            left += v*std::cos(angle); right += v*std::sin(angle);
                        }
                        if (slotClickRemaining > 0 && rate > 0.0)
                        {
                            const float env = (float)slotClickRemaining / (float)slotClickLength;
                            const float click = (float)std::sin(slotClickPhase) * env * 0.14f * metronomeLevel.load();
                            slotClickPhase += juce::MathConstants<double>::twoPi
                                            * slotClickFrequency / rate;
                            --slotClickRemaining;
                            left += click;
                            right += click;
                        }
                        const float master = gain.load(); left *= master; right *= master;
                        if (masterLimiterEnabled.load()) { const float c = juce::jlimit(0.1f,1.0f,masterLimiterCeiling.load()); left=c*std::tanh(left/c); right=c*std::tanh(right/c); }
                        output.setSample(0, base+n, left); output.setSample(1, base+n, right);
                    }
                }
                drumVoices = oldVoices; sampleRate = oldRate; currentStep = oldStep; nextStepSample = oldNext; audioClock.store(oldClock);
                setAudioChannels(0, 2);
                for (auto& b : delayBuffers) b.fill(0.0f);
                for (auto& b : reverbBuffers) b.fill(0.0f);
                delayWritePositions.fill(0); reverbWritePositions.fill(0);
                if (wasPlaying) { resetSequence.store(true); playing.store(true); }

                juce::WavAudioFormat wav;
                std::unique_ptr<juce::FileOutputStream> stream(file.createOutputStream());
                if (!stream) { status.setText("Song-WAV konnte nicht angelegt werden", juce::dontSendNotification); return; }
                auto writer = std::unique_ptr<juce::AudioFormatWriter>(wav.createWriterFor(stream.get(), rate, 2, 24, {}, 0));
                if (!writer) { status.setText("WAV-Encoder konnte nicht gestartet werden", juce::dontSendNotification); return; }
                stream.release();
                const bool ok = writer->writeFromAudioSampleBuffer(output, 0, output.getNumSamples());
                writer.reset();
                status.setText(ok ? "Song exportiert: " + file.getFileName() + " (" + juce::String(slotCount) + " Slots)" : "Fehler beim Song-Export", juce::dontSendNotification);
            });
    }

    void saveSong()
    {
        auto chooser = std::make_shared<juce::FileChooser>(
            "MintStudio-Song speichern",
            juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                .getChildFile("MintStudio-Song.mintsong"),
            "*.mintsong");

        chooser->launchAsync(juce::FileBrowserComponent::saveMode
                             | juce::FileBrowserComponent::canSelectFiles,
            [this, chooser](const juce::FileChooser& fc)
            {
                auto file = fc.getResult();
                if (file == juce::File())
                    return;
                if (file.getFileExtension().isEmpty())
                    file = file.withFileExtension("mintsong");

                juce::DynamicObject::Ptr song = new juce::DynamicObject();
                song->setProperty("format", "MintStudioSong");
                song->setProperty("version", 10);
                song->setProperty("loop", arrangerLoop.load());
                song->setProperty("bpm", bpm.load());
                song->setProperty("swing", swing.load());
                song->setProperty("masterGain", gain.load());
                song->setProperty("masterLimiterEnabled", masterLimiterEnabled.load());
                song->setProperty("masterLimiterCeiling", masterLimiterCeiling.load());
                song->setProperty("masterVolumeAutomation", masterAutomation.getPointValues());
                song->setProperty("masterAutomationSmooth", masterAutomation.isSmoothInterpolation());
                song->setProperty("masterAutomationRate", masterAutomationRate.load());

                // Vollständiger aktueller Kanal-/Sample-Zustand des Projekts.
                juce::Array<juce::var> channelLevels, channelPans, channelMutes, channelSolos;
                juce::Array<juce::var> distortions, delays, reverbs, sampleFiles, pitches;
                juce::Array<juce::var> starts, ends, reverses, chokes, fadeIns, fadeOuts, envelope;
                for (int row = 0; row < 4; ++row)
                {
                    channelLevels.add(drumGain[(size_t)row].load());
                    channelPans.add(drumPan[(size_t)row].load());
                    channelMutes.add(channelMute[(size_t)row].load());
                    channelSolos.add(channelSolo[(size_t)row].load());
                    distortions.add(channelDistortion[(size_t)row].load());
                    delays.add(channelDelayWet[(size_t)row].load());
                    reverbs.add(channelReverbWet[(size_t)row].load());
                    sampleFiles.add(samplePaths[(size_t)row]);
                    pitches.add(pitchSliders[row].getValue());
                    starts.add(sampleStart[(size_t)row].load());
                    ends.add(sampleEnd[(size_t)row].load());
                    reverses.add(reverseSample[(size_t)row].load());
                    chokes.add(chokeGroup[(size_t)row].load());
                    fadeIns.add(sampleFadeIn[(size_t)row].load());
                    fadeOuts.add(sampleFadeOut[(size_t)row].load());
                }
                for (int i = 0; i < 4; ++i)
                    envelope.add(envelopeValues[(size_t)i].load());
                song->setProperty("channelVolumes", channelLevels);
                song->setProperty("channelPans", channelPans);
                song->setProperty("channelMutes", channelMutes);
                song->setProperty("channelSolos", channelSolos);
                song->setProperty("channelDistortion", distortions);
                song->setProperty("channelDelayWet", delays);
                song->setProperty("channelReverbWet", reverbs);
                song->setProperty("sampleFiles", sampleFiles);
                song->setProperty("pitchSemitones", pitches);
                song->setProperty("sampleStarts", starts);
                song->setProperty("sampleEnds", ends);
                song->setProperty("reverseSamples", reverses);
                song->setProperty("chokeGroups", chokes);
                song->setProperty("sampleFadeIns", fadeIns);
                song->setProperty("sampleFadeOuts", fadeOuts);
                song->setProperty("envelope", envelope);

                // Piano-Roll-Noten inklusive Velocity und individueller Länge sichern.
                juce::Array<juce::var> pianoRows;
                for (int row = 0; row < 24; ++row)
                {
                    juce::Array<juce::var> activeNotes, noteVelocities, noteLengths;
                    for (int step = 0; step < 16; ++step)
                    {
                        activeNotes.add(pianoRoll.isNoteActive(row, step));
                        noteVelocities.add(pianoRoll.getNoteVelocity(row, step));
                        noteLengths.add(pianoRoll.getNoteLength(row, step));
                    }
                    juce::DynamicObject::Ptr rowObject = new juce::DynamicObject();
                    rowObject->setProperty("active", activeNotes);
                    rowObject->setProperty("velocity", noteVelocities);
                    rowObject->setProperty("length", noteLengths);
                    pianoRows.add(juce::var(rowObject.get()));
                }
                song->setProperty("pianoRoll", pianoRows);

                juce::Array<juce::var> slots;
                for (int slot = 0; slot < 8; ++slot)
                {
                    juce::DynamicObject::Ptr slotObject = new juce::DynamicObject();
                    const bool stored = arrangerSlotStored[(size_t)slot].load();
                    slotObject->setProperty("stored", stored);
                    slotObject->setProperty("bpm", arrangerBpms[(size_t)slot].load());
                    slotObject->setProperty("swing", arrangerSwings[(size_t)slot].load());
                    juce::Array<juce::var> rowData;
                    for (int row = 0; row < 4; ++row)
                    {
                        juce::Array<juce::var> stepData;
                        for (int step = 0; step < 16; ++step)
                            stepData.add(arrangerPatterns[(size_t)slot][(size_t)row][(size_t)step].load());
                        rowData.add(juce::var(stepData));
                    }
                    slotObject->setProperty("steps", rowData);
                    slotObject->setProperty("sound", createSlotSoundObject(arrangerSoundStates[(size_t)slot]));
                    slots.add(juce::var(slotObject.get()));
                }
                song->setProperty("slots", slots);
                juce::Array<juce::var> playlistRows;
                const auto& playlistData = playlistGrid.getClips();
                for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                {
                    juce::Array<juce::var> row;
                    for (int bar = 0; bar < PlaylistGridComponent::barCount; ++bar)
                        row.add(playlistData[(size_t)track][(size_t)bar]);
                    playlistRows.add(juce::var(row));
                }
                song->setProperty("playlistClips", playlistRows);
                juce::Array<juce::var> playlistMuted, playlistSolo;
                for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                {
                    playlistMuted.add(playlistGrid.isLaneMuted(track));
                    playlistSolo.add(playlistGrid.isLaneSolo(track));
                }
                song->setProperty("playlistLaneMuted", playlistMuted);
                song->setProperty("playlistLaneSolo", playlistSolo);
                juce::Array<juce::var> playlistGains;
                for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                    playlistGains.add(playlistGrid.getLaneGains()[(size_t)track]);
                song->setProperty("playlistLaneGain", playlistGains);
                juce::Array<juce::var> playlistPrograms;
                for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                    playlistPrograms.add(playlistGrid.getLanePrograms()[(size_t)track]);
                song->setProperty("playlistLaneProgram", playlistPrograms);
                juce::Array<juce::var> playlistPans;
                for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                    playlistPans.add(playlistGrid.getLanePans()[(size_t)track]);
                song->setProperty("playlistLanePan", playlistPans);
                juce::Array<juce::var> playlistTransposes;
                for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                    playlistTransposes.add(playlistGrid.getLaneTransposes()[(size_t)track]);
                song->setProperty("playlistLaneTranspose", playlistTransposes);
                juce::Array<juce::var> playlistMidiChannels;
                for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                    playlistMidiChannels.add(playlistGrid.getLaneMidiChannels()[(size_t)track]);
                song->setProperty("playlistLaneMidiChannel", playlistMidiChannels);

                const auto json = juce::JSON::toString(juce::var(song.get()), true);
                if (file.replaceWithText(json))
                    status.setText("Song gespeichert: " + file.getFileName(),
                                   juce::dontSendNotification);
                else
                    status.setText("Song konnte nicht gespeichert werden",
                                   juce::dontSendNotification);
            });
    }

    void loadSong()
    {
        auto chooser = std::make_shared<juce::FileChooser>(
            "MintStudio-Song laden",
            juce::File::getSpecialLocation(juce::File::userDocumentsDirectory),
            "*.mintsong");

        chooser->launchAsync(juce::FileBrowserComponent::openMode
                             | juce::FileBrowserComponent::canSelectFiles,
            [this, chooser](const juce::FileChooser& fc)
            {
                const auto file = fc.getResult();
                if (!file.existsAsFile())
                    return;

                juce::var parsed;
                const auto parseResult = juce::JSON::parse(file.loadFileAsString(), parsed);
                if (parseResult.failed() || !parsed.isObject())
                {
                    status.setText("Ungültige Song-Datei", juce::dontSendNotification);
                    return;
                }

                auto* object = parsed.getDynamicObject();
                if (object->getProperty("format").toString() != "MintStudioSong")
                {
                    status.setText("Datei ist kein MintStudio-Song", juce::dontSendNotification);
                    return;
                }

                const auto slots = object->getProperty("slots");
                if (!slots.isArray() || slots.getArray()->size() != 8)
                {
                    status.setText("Song-Datei enthält nicht acht Slots", juce::dontSendNotification);
                    return;
                }

                // Erst vollständig validieren, dann den Arranger überschreiben.
                bool valid = true;
                for (int slot = 0; slot < 8 && valid; ++slot)
                {
                    const auto slotValue = slots.getArray()->getReference(slot);
                    if (!slotValue.isObject()) { valid = false; break; }
                    auto* slotObject = slotValue.getDynamicObject();
                    const auto rows = slotObject->getProperty("steps");
                    if (!rows.isArray() || rows.getArray()->size() != 4) { valid = false; break; }
                    for (int row = 0; row < 4 && valid; ++row)
                    {
                        const auto rowValue = rows.getArray()->getReference(row);
                        if (!rowValue.isArray() || rowValue.getArray()->size() != 16)
                            valid = false;
                    }
                }
                if (!valid)
                {
                    status.setText("Song-Datei enthält ungültige Pattern-Daten",
                                   juce::dontSendNotification);
                    return;
                }

                // Piano-Roll-Daten sind optional, damit ältere Song-Versionen ladbar bleiben.
                const auto pianoRows = object->getProperty("pianoRoll");
                if (pianoRows.isArray())
                {
                    if (pianoRows.getArray()->size() != 24)
                    {
                        status.setText("Song-Datei enthält ungültige Piano-Roll-Daten",
                                       juce::dontSendNotification);
                        return;
                    }
                    for (int row = 0; row < 24; ++row)
                    {
                        const auto rowValue = pianoRows.getArray()->getReference(row);
                        if (!rowValue.isObject())
                        {
                            status.setText("Song-Datei enthält ungültige Piano-Roll-Daten",
                                           juce::dontSendNotification);
                            return;
                        }
                        auto* rowObject = rowValue.getDynamicObject();
                        const auto activeNotes = rowObject->getProperty("active");
                        const auto noteVelocities = rowObject->getProperty("velocity");
                        const auto noteLengths = rowObject->getProperty("length");
                        if (!activeNotes.isArray() || activeNotes.getArray()->size() != 16
                            || !noteVelocities.isArray() || noteVelocities.getArray()->size() != 16
                            || !noteLengths.isArray() || noteLengths.getArray()->size() != 16)
                        {
                            status.setText("Song-Datei enthält ungültige Piano-Roll-Daten",
                                           juce::dontSendNotification);
                            return;
                        }
                    }
                    for (int row = 0; row < 24; ++row)
                    {
                        auto* rowObject = pianoRows.getArray()->getReference(row).getDynamicObject();
                        const auto activeNotes = rowObject->getProperty("active");
                        const auto noteVelocities = rowObject->getProperty("velocity");
                        const auto noteLengths = rowObject->getProperty("length");
                        for (int step = 0; step < 16; ++step)
                            pianoRoll.setNoteData(row, step,
                                (bool)activeNotes.getArray()->getReference(step),
                                (float)(double)noteVelocities.getArray()->getReference(step),
                                (float)(double)noteLengths.getArray()->getReference(step));
                    }
                }
                else
                {
                    // Ältere Projekte besitzen noch keine Piano-Roll-Spur.
                    pianoRoll.clearAllNotes();
                }
                // Undo-Schritte aus einem zuvor geöffneten Projekt nicht übernehmen.
                pianoRoll.clearUndoHistory();

                for (int slot = 0; slot < 8; ++slot)
                {
                    auto* slotObject = slots.getArray()->getReference(slot).getDynamicObject();
                    const bool stored = (bool)slotObject->getProperty("stored");
                    arrangerSlotStored[(size_t)slot].store(stored);
                    arrangerBpms[(size_t)slot].store(juce::jlimit(60.0, 200.0,
                        (double)slotObject->getProperty("bpm")));
                    arrangerSwings[(size_t)slot].store(juce::jlimit(0.0f, 0.45f,
                        (float)(double)slotObject->getProperty("swing")));
                    const auto rows = slotObject->getProperty("steps");
                    for (int row = 0; row < 4; ++row)
                    {
                        const auto rowValue = rows.getArray()->getReference(row);
                        for (int step = 0; step < 16; ++step)
                            arrangerPatterns[(size_t)slot][(size_t)row][(size_t)step].store(
                                (bool)rowValue.getArray()->getReference(step));
                    }
                    if (slotObject->hasProperty("sound"))
                        readSlotSoundObject(slot, slotObject->getProperty("sound"));
                    arrangerSlotButtons[slot].setButtonText(stored
                        ? "SLOT " + juce::String(slot + 1) + " ✓"
                        : "STORE " + juce::String(slot + 1));
                }

                // Playlist-Clipdaten sind optional: ältere Song-Dateien bleiben kompatibel.
                PlaylistGridComponent::ClipGrid loadedPlaylist {};
                const auto playlistRows = object->getProperty("playlistClips");
                if (playlistRows.isArray())
                {
                    if (playlistRows.getArray()->size() != PlaylistGridComponent::trackCount)
                    {
                        status.setText("Song-Datei enthält ungültige Playlist-Daten", juce::dontSendNotification);
                        return;
                    }
                    bool playlistValid = true;
                    for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                    {
                        const auto row = playlistRows.getArray()->getReference(track);
                        if (!row.isArray() || row.getArray()->size() != PlaylistGridComponent::barCount)
                        { playlistValid = false; break; }
                        for (int bar = 0; bar < PlaylistGridComponent::barCount; ++bar)
                            loadedPlaylist[(size_t)track][(size_t)bar] =
                                (bool)row.getArray()->getReference(bar);
                    }
                    if (!playlistValid)
                    {
                        status.setText("Song-Datei enthält ungültige Playlist-Daten", juce::dontSendNotification);
                        return;
                    }
                }
                playlistGrid.setClips(loadedPlaylist);
                std::array<bool, PlaylistGridComponent::trackCount> loadedMuted {};
                std::array<bool, PlaylistGridComponent::trackCount> loadedSolo {};
                const auto mutedValues = object->getProperty("playlistLaneMuted");
                const auto soloValues = object->getProperty("playlistLaneSolo");
                if (mutedValues.isArray() && mutedValues.getArray()->size() == PlaylistGridComponent::trackCount)
                    for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                        loadedMuted[(size_t)track] = (bool)mutedValues.getArray()->getReference(track);
                if (soloValues.isArray() && soloValues.getArray()->size() == PlaylistGridComponent::trackCount)
                    for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                        loadedSolo[(size_t)track] = (bool)soloValues.getArray()->getReference(track);
                playlistGrid.setLaneStates(loadedMuted, loadedSolo);
                std::array<float, PlaylistGridComponent::trackCount> loadedGains;
                loadedGains.fill(1.0f);
                const auto gainValues = object->getProperty("playlistLaneGain");
                if (gainValues.isArray() && gainValues.getArray()->size() == PlaylistGridComponent::trackCount)
                    for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                        loadedGains[(size_t)track] = juce::jlimit(0.0f, 1.0f,
                            (float)(double)gainValues.getArray()->getReference(track));
                playlistGrid.setLaneGains(loadedGains);
                std::array<int, PlaylistGridComponent::trackCount> loadedPrograms {};
                const auto programValues = object->getProperty("playlistLaneProgram");
                if (programValues.isArray() && programValues.getArray()->size() == PlaylistGridComponent::trackCount)
                    for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                        loadedPrograms[(size_t)track] = juce::jlimit(0, 127,
                            (int)programValues.getArray()->getReference(track));
                playlistGrid.setLanePrograms(loadedPrograms);
                std::array<int, PlaylistGridComponent::trackCount> loadedPans {};
                const auto panValues = object->getProperty("playlistLanePan");
                if (panValues.isArray() && panValues.getArray()->size() == PlaylistGridComponent::trackCount)
                    for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                        loadedPans[(size_t)track] = juce::jlimit(-100, 100,
                            (int)panValues.getArray()->getReference(track));
                playlistGrid.setLanePans(loadedPans);
                std::array<int, PlaylistGridComponent::trackCount> loadedTransposes {};
                const auto transposeValues = object->getProperty("playlistLaneTranspose");
                if (transposeValues.isArray() && transposeValues.getArray()->size() == PlaylistGridComponent::trackCount)
                    for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                        loadedTransposes[(size_t)track] = juce::jlimit(-24, 24,
                            (int)transposeValues.getArray()->getReference(track));
                playlistGrid.setLaneTransposes(loadedTransposes);
                std::array<int, PlaylistGridComponent::trackCount> loadedMidiChannels
                    { 2, 3, 4, 5, 6, 7, 8, 9 };
                const auto midiChannelValues = object->getProperty("playlistLaneMidiChannel");
                if (midiChannelValues.isArray()
                    && midiChannelValues.getArray()->size() == PlaylistGridComponent::trackCount)
                    for (int track = 0; track < PlaylistGridComponent::trackCount; ++track)
                        loadedMidiChannels[(size_t)track] = juce::jlimit(2, 16,
                            (int)midiChannelValues.getArray()->getReference(track));
                playlistGrid.setLaneMidiChannels(loadedMidiChannels);

                const bool loop = (bool)object->getProperty("loop");
                arrangerLoop.store(loop);
                loopSongButton.setToggleState(loop, juce::dontSendNotification);
                loopSongButton.setButtonText(loop ? "LOOP: ON" : "LOOP: OFF");
                arrangerEnabled.store(false);
                playing.store(false);
                arrangerPosition.store(-1);

                // Version 1 Songs bleiben ladbar; zusätzliche Projektwerte sind optional.
                const double loadedBpm = juce::jlimit(60.0, 200.0,
                    (double)(object->hasProperty("bpm") ? object->getProperty("bpm") : juce::var(bpm.load())));
                const float loadedSwing = juce::jlimit(0.0f, 0.45f,
                    (float)(double)(object->hasProperty("swing") ? object->getProperty("swing") : juce::var(swing.load())));
                const float loadedMaster = juce::jlimit(0.0f, 1.0f,
                    (float)(double)(object->hasProperty("masterGain") ? object->getProperty("masterGain") : juce::var(gain.load())));
                bpm.store(loadedBpm);
                swing.store(loadedSwing);
                gain.store(loadedMaster);
                bpmSlider.setValue(loadedBpm, juce::dontSendNotification);
                swingSlider.setValue(loadedSwing, juce::dontSendNotification);
                volume.setValue(loadedMaster, juce::dontSendNotification);

                masterLimiterEnabled.store((bool)(object->hasProperty("masterLimiterEnabled") ? object->getProperty("masterLimiterEnabled") : juce::var(masterLimiterEnabled.load())));
                limiterButton.setToggleState(masterLimiterEnabled.load(), juce::dontSendNotification);
                const float ceiling = juce::jlimit(0.10f, 1.0f,
                    (float)(double)(object->hasProperty("masterLimiterCeiling") ? object->getProperty("masterLimiterCeiling") : juce::var(masterLimiterCeiling.load())));
                masterLimiterCeiling.store(ceiling);
                limiterSlider.setValue(ceiling, juce::dontSendNotification);

                // Version-4-Songs speichern die 16 Master-Automationspunkte;
                // ältere Songs behalten die aktuell eingestellte Kurve bei.
                const auto automationValues = object->getProperty("masterVolumeAutomation");
                if (automationValues.isArray() && automationValues.getArray()->size() == 16)
                    masterAutomation.setPointValues(*automationValues.getArray());
                const bool smoothAutomation = (bool)(object->hasProperty("masterAutomationSmooth")
                    ? object->getProperty("masterAutomationSmooth") : juce::var(false));
                masterAutomation.setSmoothInterpolation(smoothAutomation);
                automationSmoothButton.setToggleState(smoothAutomation, juce::dontSendNotification);
                automationSmoothButton.setButtonText(smoothAutomation ? "SMOOTH" : "LINEAR");
                const float loadedAutomationRate = juce::jlimit(0.10f, 8.0f,
                    (float)(double)(object->hasProperty("masterAutomationRate")
                        ? object->getProperty("masterAutomationRate") : juce::var(1.0)));
                masterAutomationRate.store(loadedAutomationRate);
                automationRateSlider.setValue(loadedAutomationRate, juce::dontSendNotification);

                const auto channelLevels = object->getProperty("channelVolumes");
                const auto channelPans = object->getProperty("channelPans");
                const auto channelMutes = object->getProperty("channelMutes");
                const auto channelSolos = object->getProperty("channelSolos");
                const auto distortions = object->getProperty("channelDistortion");
                const auto delays = object->getProperty("channelDelayWet");
                const auto reverbs = object->getProperty("channelReverbWet");
                const auto pitches = object->getProperty("pitchSemitones");
                const auto starts = object->getProperty("sampleStarts");
                const auto ends = object->getProperty("sampleEnds");
                const auto reverses = object->getProperty("reverseSamples");
                const auto chokes = object->getProperty("chokeGroups");
                const auto fadeIns = object->getProperty("sampleFadeIns");
                const auto fadeOuts = object->getProperty("sampleFadeOuts");
                const auto envelope = object->getProperty("envelope");

                for (int row = 0; row < 4; ++row)
                {
                    if (channelLevels.isArray() && channelLevels.getArray()->size() == 4)
                    {
                        const float v = juce::jlimit(0.0f, 1.0f,
                            (float)(double)channelLevels.getArray()->getReference(row));
                        drumGain[(size_t)row].store(v);
                        channelVolumes[row].setValue(v, juce::dontSendNotification);
                    }
                    if (channelPans.isArray() && channelPans.getArray()->size() == 4)
                    {
                        const float v = juce::jlimit(-1.0f, 1.0f,
                            (float)(double)channelPans.getArray()->getReference(row));
                        drumPan[(size_t)row].store(v);
                        panSliders[row].setValue(v, juce::dontSendNotification);
                    }
                    if (channelMutes.isArray() && channelMutes.getArray()->size() == 4)
                    {
                        const bool v = (bool)channelMutes.getArray()->getReference(row);
                        channelMute[(size_t)row].store(v);
                        muteButtons[row].setToggleState(v, juce::dontSendNotification);
                    }
                    if (channelSolos.isArray() && channelSolos.getArray()->size() == 4)
                    {
                        const bool v = (bool)channelSolos.getArray()->getReference(row);
                        channelSolo[(size_t)row].store(v);
                        soloButtons[row].setToggleState(v, juce::dontSendNotification);
                    }
                    if (distortions.isArray() && distortions.getArray()->size() == 4)
                        channelDistortion[(size_t)row].store(juce::jlimit(0.0f, 1.0f,
                            (float)(double)distortions.getArray()->getReference(row)));
                    if (delays.isArray() && delays.getArray()->size() == 4)
                        channelDelayWet[(size_t)row].store(juce::jlimit(0.0f, 1.0f,
                            (float)(double)delays.getArray()->getReference(row)));
                    if (reverbs.isArray() && reverbs.getArray()->size() == 4)
                        channelReverbWet[(size_t)row].store(juce::jlimit(0.0f, 1.0f,
                            (float)(double)reverbs.getArray()->getReference(row)));
                    if (pitches.isArray() && pitches.getArray()->size() == 4)
                        pitchSliders[row].setValue(juce::jlimit(-24.0, 24.0,
                            (double)pitches.getArray()->getReference(row)), juce::sendNotificationSync);

                    const float start = starts.isArray() && starts.getArray()->size() == 4
                        ? juce::jlimit(0.0f, 0.95f, (float)(double)starts.getArray()->getReference(row)) : 0.0f;
                    const float end = ends.isArray() && ends.getArray()->size() == 4
                        ? juce::jlimit(start + 0.0001f, 1.0f, (float)(double)ends.getArray()->getReference(row)) : 1.0f;
                    sampleStart[(size_t)row].store(start);
                    sampleEnd[(size_t)row].store(end);
                    startSliders[row].setValue(start, juce::dontSendNotification);
                    endSliders[row].setValue(end, juce::dontSendNotification);
                    const bool reverse = reverses.isArray() && reverses.getArray()->size() == 4
                        ? (bool)reverses.getArray()->getReference(row) : false;
                    reverseSample[(size_t)row].store(reverse);
                    reverseButtons[row].setToggleState(reverse, juce::dontSendNotification);
                    const int choke = chokes.isArray() && chokes.getArray()->size() == 4
                        ? juce::jlimit(0, 4, (int)chokes.getArray()->getReference(row)) : 0;
                    chokeGroup[(size_t)row].store(choke);
                    chokeGroups[row].setSelectedId(choke + 1, juce::dontSendNotification);
                    const float fadeIn = fadeIns.isArray() && fadeIns.getArray()->size() == 4
                        ? juce::jlimit(0.0f, 1.0f, (float)(double)fadeIns.getArray()->getReference(row)) : 0.0f;
                    const float fadeOut = fadeOuts.isArray() && fadeOuts.getArray()->size() == 4
                        ? juce::jlimit(0.0f, 2.0f, (float)(double)fadeOuts.getArray()->getReference(row)) : 0.0f;
                    sampleFadeIn[(size_t)row].store(fadeIn);
                    sampleFadeOut[(size_t)row].store(fadeOut);
                }
                if (envelope.isArray() && envelope.getArray()->size() == 4)
                    for (int i = 0; i < 4; ++i)
                    {
                        const float lo = i == 2 ? 0.0f : 0.001f;
                        const float hi = i == 2 ? 1.0f : 2.0f;
                        const float v = juce::jlimit(lo, hi,
                            (float)(double)envelope.getArray()->getReference(i));
                        envelopeValues[(size_t)i].store(v);
                        envelopeSliders[i].setValue(v, juce::dontSendNotification);
                    }

                bool missingSample = false;
                const auto sampleFiles = object->getProperty("sampleFiles");
                // Bei älteren v1-Songs gibt es keine Sample-Liste: vorhandene Samples behalten.
                if (sampleFiles.isArray() && sampleFiles.getArray()->size() == 4)
                {
                    for (int row = 0; row < 4; ++row)
                    {
                        const juce::String path = sampleFiles.getArray()->getReference(row).toString();
                        if (path.isNotEmpty())
                        {
                            const juce::File sampleFile(path);
                            if (!sampleFile.existsAsFile() || !loadDrumSampleFromFile(row, sampleFile, false))
                            {
                                samplePointers[(size_t)row].store(nullptr);
                                samplePaths[(size_t)row].clear();
                                missingSample = true;
                            }
                        }
                        else
                        {
                            samplePointers[(size_t)row].store(nullptr);
                            samplePaths[(size_t)row].clear();
                        }
                    }
                }
                const int selectedRow = juce::jlimit(0, 3, sampleSelect.getSelectedId() - 1);
                fadeInSlider.setValue(sampleFadeIn[(size_t)selectedRow].load(), juce::dontSendNotification);
                fadeOutSlider.setValue(sampleFadeOut[(size_t)selectedRow].load(), juce::dontSendNotification);
                fxSliders[0].setValue(channelDistortion[(size_t)selectedRow].load(), juce::dontSendNotification);
                fxSliders[1].setValue(channelDelayWet[(size_t)selectedRow].load(), juce::dontSendNotification);
                fxSliders[2].setValue(channelReverbWet[(size_t)selectedRow].load(), juce::dontSendNotification);
                resetSequence.store(true);
                repaint();

                status.setText(missingSample
                    ? "Song geladen; mindestens ein Sample-Pfad fehlt"
                    : "Song inkl. Mixer und Samples geladen: " + file.getFileName(),
                    juce::dontSendNotification);
            });
    }

    void savePatternBanks()
    {
        auto chooser = std::make_shared<juce::FileChooser>(
            "MintStudio – Pattern-Bänke speichern",
            juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                .getChildFile("MintStudio-Banks.mintbanks"),
            "*.mintbanks");

        chooser->launchAsync(juce::FileBrowserComponent::saveMode
                             | juce::FileBrowserComponent::canSelectFiles
                             | juce::FileBrowserComponent::warnAboutOverwriting,
            [this, chooser](const juce::FileChooser& fc)
            {
                auto file = fc.getResult();
                if (file == juce::File())
                    return;
                if (file.getFileExtension().isEmpty())
                    file = file.withFileExtension("mintbanks");

                juce::DynamicObject::Ptr root = new juce::DynamicObject();
                root->setProperty("format", "MintStudio Pattern Banks");
                root->setProperty("version", 2);
                juce::Array<juce::var> slots;
                for (int bank = 0; bank < (int)patternBanks.size(); ++bank)
                {
                    juce::DynamicObject::Ptr slot = new juce::DynamicObject();
                    const bool valid = patternBankValid[(size_t)bank];
                    slot->setProperty("valid", valid);
                    juce::Array<juce::var> activeRows, velocityRows, trackSwings;
                    for (int row = 0; row < 4; ++row)
                    {
                        juce::Array<juce::var> active, velocities;
                        for (int step = 0; step < 16; ++step)
                        {
                            active.add(valid && patternBanks[(size_t)bank].active[(size_t)row][(size_t)step]);
                            velocities.add(valid
                                ? patternBanks[(size_t)bank].velocities[(size_t)row][(size_t)step] * 127.0f
                                : 100.0f);
                        }
                        activeRows.add(juce::var(active));
                        velocityRows.add(juce::var(velocities));
                        trackSwings.add(valid
                            ? patternBanks[(size_t)bank].trackSwing[(size_t)row] : 0.0f);
                    }
                    slot->setProperty("steps", activeRows);
                    slot->setProperty("velocities", velocityRows);
                    slot->setProperty("trackSwing", trackSwings);
                    slots.add(juce::var(slot.get()));
                }
                root->setProperty("banks", slots);
                const auto json = juce::JSON::toString(juce::var(root.get()), true);
                if (file.replaceWithText(json))
                    status.setText("Acht Pattern-Bänke gespeichert: " + file.getFileName(),
                                   juce::dontSendNotification);
                else
                    status.setText("Pattern-Bänke konnten nicht gespeichert werden",
                                   juce::dontSendNotification);
            });
    }

    void loadPatternBanks()
    {
        auto chooser = std::make_shared<juce::FileChooser>(
            "MintStudio – Pattern-Bänke laden",
            juce::File::getSpecialLocation(juce::File::userDocumentsDirectory),
            "*.mintbanks");

        chooser->launchAsync(juce::FileBrowserComponent::openMode
                             | juce::FileBrowserComponent::canSelectFiles,
            [this, chooser](const juce::FileChooser& fc)
            {
                const auto file = fc.getResult();
                if (!file.existsAsFile())
                    return;

                juce::var parsed;
                const auto parseResult = juce::JSON::parse(file.loadFileAsString(), parsed);
                if (parseResult.failed() || !parsed.isObject())
                {
                    status.setText("Ungültige Bank-Datei", juce::dontSendNotification);
                    return;
                }

                auto* root = parsed.getDynamicObject();
                const int bankFileVersion = (int)root->getProperty("version");
                if (root->getProperty("format").toString() != "MintStudio Pattern Banks"
                    || (bankFileVersion != 1 && bankFileVersion != 2))
                {
                    status.setText("Dieses Bank-Dateiformat wird nicht unterstützt",
                                   juce::dontSendNotification);
                    return;
                }
                const auto bankValues = root->getProperty("banks");
                if (!bankValues.isArray() || bankValues.getArray()->size() != 8)
                {
                    status.setText("Bank-Datei muss genau acht Slots enthalten",
                                   juce::dontSendNotification);
                    return;
                }

                std::array<PatternSnapshot, 8> loadedBanks {};
                std::array<bool, 8> loadedValid {};
                for (int bank = 0; bank < 8; ++bank)
                {
                    const auto slotValue = bankValues.getArray()->getReference(bank);
                    if (!slotValue.isObject())
                    {
                        status.setText("Bank-Datei enthält einen ungültigen Slot",
                                       juce::dontSendNotification);
                        return;
                    }
                    auto* slot = slotValue.getDynamicObject();
                    loadedValid[(size_t)bank] = (bool)slot->getProperty("valid");
                    if (!loadedValid[(size_t)bank])
                        continue;

                    const auto activeRows = slot->getProperty("steps");
                    const auto velocityRows = slot->getProperty("velocities");
                    const auto swingValues = slot->getProperty("trackSwing");
                    if (!activeRows.isArray() || activeRows.getArray()->size() != 4
                        || !velocityRows.isArray() || velocityRows.getArray()->size() != 4
                        || (bankFileVersion >= 2 && (!swingValues.isArray()
                            || swingValues.getArray()->size() != 4)))
                    {
                        status.setText("Eine Bank enthält ungültige Spur-Daten",
                                       juce::dontSendNotification);
                        return;
                    }

                    for (int row = 0; row < 4; ++row)
                    {
                        loadedBanks[(size_t)bank].trackSwing[(size_t)row] =
                            bankFileVersion >= 2
                                ? juce::jlimit(0.0f, 0.45f, (float)(double)
                                    swingValues.getArray()->getReference(row))
                                : 0.0f;
                        const auto activeRow = activeRows.getArray()->getReference(row);
                        const auto velocityRow = velocityRows.getArray()->getReference(row);
                        if (!activeRow.isArray() || activeRow.getArray()->size() != 16
                            || !velocityRow.isArray() || velocityRow.getArray()->size() != 16)
                        {
                            status.setText("Eine Bank enthält ungültige Step- oder Velocity-Daten",
                                           juce::dontSendNotification);
                            return;
                        }
                        for (int step = 0; step < 16; ++step)
                        {
                            loadedBanks[(size_t)bank].active[(size_t)row][(size_t)step] =
                                (bool)activeRow.getArray()->getReference(step);
                            const float velocity = (float)(double)
                                velocityRow.getArray()->getReference(step);
                            loadedBanks[(size_t)bank].velocities[(size_t)row][(size_t)step] =
                                juce::jlimit(1.0f, 127.0f, velocity) / 127.0f;
                        }
                    }
                }

                patternBanks = loadedBanks;
                patternBankValid = loadedValid;
                const int selected = juce::jlimit(1, 8, patternBankSelect.getSelectedId());
                if (loadedValid[(size_t)(selected - 1)])
                {
                    restorePatternSnapshot(loadedBanks[(size_t)(selected - 1)]);
                    commitPatternHistory();
                }
                status.setText("Pattern-Bänke geladen: " + file.getFileName(),
                               juce::dontSendNotification);
            });
    }

    void savePattern()
    {
        auto chooser = std::make_shared<juce::FileChooser>(
            "MintStudio-Pattern speichern",
            juce::File::getSpecialLocation(juce::File::userDocumentsDirectory)
                .getChildFile("MintStudio-Pattern.mintpattern"),
            "*.mintpattern");

        chooser->launchAsync(juce::FileBrowserComponent::saveMode
                             | juce::FileBrowserComponent::canSelectFiles,
            [this, chooser](const juce::FileChooser& fc)
            {
                auto file = fc.getResult();
                if (file == juce::File())
                    return;
                if (file.getFileExtension().isEmpty())
                    file = file.withFileExtension("mintpattern");

                juce::DynamicObject::Ptr pattern = new juce::DynamicObject();
                pattern->setProperty("version", 3);
                pattern->setProperty("bpm", bpm.load());
                pattern->setProperty("swing", swing.load());
                pattern->setProperty("masterGain", gain.load());

                juce::Array<juce::var> channelLevels, channelPans, channelMutes, channelSolos;
                for (int row = 0; row < 4; ++row)
                {
                    channelLevels.add(drumGain[(size_t)row].load());
                    channelPans.add(drumPan[(size_t)row].load());
                    channelMutes.add(channelMute[(size_t)row].load());
                    channelSolos.add(channelSolo[(size_t)row].load());
                }
                pattern->setProperty("channelVolumes", channelLevels);
                pattern->setProperty("channelPans", channelPans);
                pattern->setProperty("channelMutes", channelMutes);
                pattern->setProperty("channelSolos", channelSolos);
                juce::Array<juce::var> distortions, delays, reverbs;
                for (int row = 0; row < 4; ++row)
                {
                    distortions.add(channelDistortion[(size_t)row].load());
                    delays.add(channelDelayWet[(size_t)row].load());
                    reverbs.add(channelReverbWet[(size_t)row].load());
                }
                pattern->setProperty("channelDistortion", distortions);
                pattern->setProperty("channelDelayWet", delays);
                pattern->setProperty("channelReverbWet", reverbs);

                juce::Array<juce::var> sampleFiles;
                for (int row = 0; row < 4; ++row)
                    sampleFiles.add(samplePaths[(size_t)row]);
                pattern->setProperty("sampleFiles", sampleFiles);

                juce::Array<juce::var> pitches;
                for (int row = 0; row < 4; ++row)
                    pitches.add(pitchSliders[row].getValue());
                pattern->setProperty("pitchSemitones", pitches);

                juce::Array<juce::var> starts, ends, reverses, chokes, fadeIns, fadeOuts, envelope;
                for (int row = 0; row < 4; ++row)
                {
                    starts.add(sampleStart[(size_t)row].load());
                    ends.add(sampleEnd[(size_t)row].load());
                    reverses.add(reverseSample[(size_t)row].load());
                    chokes.add(chokeGroup[(size_t)row].load());
                    fadeIns.add(sampleFadeIn[(size_t)row].load());
                    fadeOuts.add(sampleFadeOut[(size_t)row].load());
                }
                for (int i = 0; i < 4; ++i)
                    envelope.add(envelopeValues[(size_t)i].load());
                pattern->setProperty("sampleStarts", starts);
                pattern->setProperty("sampleEnds", ends);
                pattern->setProperty("reverseSamples", reverses);
                pattern->setProperty("chokeGroups", chokes);
                pattern->setProperty("sampleFadeIns", fadeIns);
                pattern->setProperty("sampleFadeOuts", fadeOuts);
                pattern->setProperty("envelope", envelope);

                juce::Array<juce::var> rows;
                for (int row = 0; row < 4; ++row)
                {
                    juce::Array<juce::var> rowSteps;
                    for (int col = 0; col < 16; ++col)
                        rowSteps.add(steps[row][col].load());
                    rows.add(juce::var(rowSteps));
                }
                pattern->setProperty("steps", rows);
                juce::Array<juce::var> velocityRows;
                for (int row = 0; row < 4; ++row)
                {
                    juce::Array<juce::var> rowVelocities;
                    for (int col = 0; col < 16; ++col)
                        rowVelocities.add(stepVelocities[(size_t)row][(size_t)col].load() * 127.0f);
                    velocityRows.add(juce::var(rowVelocities));
                }
                pattern->setProperty("velocities", velocityRows);

                const auto json = juce::JSON::toString(juce::var(pattern.get()), true);
                if (file.replaceWithText(json))
                    status.setText("Pattern gespeichert: " + file.getFileName(),
                                   juce::dontSendNotification);
                else
                    status.setText("Pattern konnte nicht gespeichert werden",
                                   juce::dontSendNotification);
            });
    }

    void loadPattern()
    {
        auto chooser = std::make_shared<juce::FileChooser>(
            "MintStudio-Pattern laden",
            juce::File::getSpecialLocation(juce::File::userDocumentsDirectory),
            "*.mintpattern");

        chooser->launchAsync(juce::FileBrowserComponent::openMode
                             | juce::FileBrowserComponent::canSelectFiles,
            [this, chooser](const juce::FileChooser& fc)
            {
                const auto file = fc.getResult();
                if (!file.existsAsFile())
                    return;

                juce::var parsed;
                const auto parseResult = juce::JSON::parse(file.loadFileAsString(), parsed);
                if (parseResult.failed() || !parsed.isObject())
                {
                    status.setText("Ungültige Pattern-Datei",
                                   juce::dontSendNotification);
                    return;
                }

                auto* object = parsed.getDynamicObject();
                const auto rows = object->getProperty("steps");
                if (!rows.isArray() || rows.getArray()->size() != 4)
                {
                    status.setText("Pattern-Format wird nicht unterstützt",
                                   juce::dontSendNotification);
                    return;
                }

                for (int row = 0; row < 4; ++row)
                {
                    const auto rowValue = rows.getArray()->getReference(row);
                    if (!rowValue.isArray() || rowValue.getArray()->size() != 16)
                    {
                        status.setText("Pattern enthält ungültige Step-Daten",
                                       juce::dontSendNotification);
                        return;
                    }
                }

                for (int row = 0; row < 4; ++row)
                {
                    const auto rowValue = rows.getArray()->getReference(row);
                    for (int col = 0; col < 16; ++col)
                        setStep(row, col,
                            (bool)rowValue.getArray()->getReference(col));
                }
                const auto velocityRows = object->getProperty("velocities");
                bool validVelocities = velocityRows.isArray()
                    && velocityRows.getArray()->size() == 4;
                if (validVelocities)
                    for (int row = 0; row < 4; ++row)
                    {
                        const auto rowValue = velocityRows.getArray()->getReference(row);
                        if (!rowValue.isArray() || rowValue.getArray()->size() != 16)
                            validVelocities = false;
                    }
                for (int row = 0; row < 4; ++row)
                    for (int col = 0; col < 16; ++col)
                    {
                        const float velocity = validVelocities
                            ? juce::jlimit(1.0f, 127.0f, (float)(double)
                                velocityRows.getArray()->getReference(row).getArray()->getReference(col))
                            : 100.0f;
                        stepVelocities[(size_t)row][(size_t)col].store(velocity / 127.0f);
                    }
                velocitySlider.setValue(stepVelocities[(size_t)selectedVelocityRow][(size_t)selectedVelocityStep].load() * 127.0f,
                                        juce::dontSendNotification);
                updateVelocityLabel();

                const double loadedBpm = juce::jlimit(
                    60.0, 200.0, (double)object->getProperty("bpm"));
                const float loadedSwing = juce::jlimit(
                    0.0f, 0.45f, (float)(double)object->getProperty("swing"));
                const float loadedMaster = juce::jlimit(
                    0.0f, 1.0f, (float)(double)object->getProperty("masterGain"));
                bpm.store(loadedBpm);
                swing.store(loadedSwing);
                gain.store(loadedMaster);
                bpmSlider.setValue(loadedBpm, juce::dontSendNotification);
                swingSlider.setValue(loadedSwing, juce::dontSendNotification);
                volume.setValue(loadedMaster, juce::dontSendNotification);

                const auto channelLevels = object->getProperty("channelVolumes");
                if (channelLevels.isArray() && channelLevels.getArray()->size() == 4)
                {
                    for (int row = 0; row < 4; ++row)
                    {
                        const float level = juce::jlimit(
                            0.0f, 1.0f,
                            (float)(double)channelLevels.getArray()->getReference(row));
                        drumGain[(size_t)row].store(level);
                        channelVolumes[row].setValue(level, juce::dontSendNotification);
                    }
                }

                const auto channelPans = object->getProperty("channelPans");
                if (channelPans.isArray() && channelPans.getArray()->size() == 4)
                {
                    for (int row = 0; row < 4; ++row)
                    {
                        const float pan = juce::jlimit(-1.0f, 1.0f,
                            (float)(double)channelPans.getArray()->getReference(row));
                        drumPan[(size_t)row].store(pan);
                        panSliders[row].setValue(pan, juce::dontSendNotification);
                    }
                }

                const auto channelMutes = object->getProperty("channelMutes");
                if (channelMutes.isArray() && channelMutes.getArray()->size() == 4)
                    for (int row = 0; row < 4; ++row)
                    {
                        const bool muted = (bool)channelMutes.getArray()->getReference(row);
                        channelMute[(size_t)row].store(muted);
                        muteButtons[row].setToggleState(muted, juce::dontSendNotification);
                    }
                const auto channelSolos = object->getProperty("channelSolos");
                if (channelSolos.isArray() && channelSolos.getArray()->size() == 4)
                    for (int row = 0; row < 4; ++row)
                    {
                        const bool soloed = (bool)channelSolos.getArray()->getReference(row);
                        channelSolo[(size_t)row].store(soloed);
                        soloButtons[row].setToggleState(soloed, juce::dontSendNotification);
                    }

                const auto distortions = object->getProperty("channelDistortion");
                const auto delays = object->getProperty("channelDelayWet");
                const auto reverbs = object->getProperty("channelReverbWet");
                for (int row = 0; row < 4; ++row)
                {
                    const float distortion = distortions.isArray() && distortions.getArray()->size() == 4
                        ? juce::jlimit(0.0f, 1.0f, (float)(double)distortions.getArray()->getReference(row)) : 0.0f;
                    const float delay = delays.isArray() && delays.getArray()->size() == 4
                        ? juce::jlimit(0.0f, 1.0f, (float)(double)delays.getArray()->getReference(row)) : 0.0f;
                    const float reverb = reverbs.isArray() && reverbs.getArray()->size() == 4
                        ? juce::jlimit(0.0f, 1.0f, (float)(double)reverbs.getArray()->getReference(row)) : 0.0f;
                    channelDistortion[(size_t)row].store(distortion);
                    channelDelayWet[(size_t)row].store(delay);
                    channelReverbWet[(size_t)row].store(reverb);
                }
                const int selectedFxRow = juce::jlimit(0, 3, sampleSelect.getSelectedId() - 1);
                fxSliders[0].setValue(channelDistortion[(size_t)selectedFxRow].load(), juce::dontSendNotification);
                fxSliders[1].setValue(channelDelayWet[(size_t)selectedFxRow].load(), juce::dontSendNotification);
                fxSliders[2].setValue(channelReverbWet[(size_t)selectedFxRow].load(), juce::dontSendNotification);

                const auto pitches = object->getProperty("pitchSemitones");
                if (pitches.isArray() && pitches.getArray()->size() == 4)
                {
                    for (int row = 0; row < 4; ++row)
                    {
                        const float semitones = juce::jlimit(
                            -24.0f, 24.0f,
                            (float)(double)pitches.getArray()->getReference(row));
                        pitchSliders[row].setValue(semitones, juce::sendNotificationSync);
                    }
                }

                const auto starts = object->getProperty("sampleStarts");
                const auto ends = object->getProperty("sampleEnds");
                const auto reverses = object->getProperty("reverseSamples");
                const auto chokes = object->getProperty("chokeGroups");
                const auto fadeIns = object->getProperty("sampleFadeIns");
                const auto fadeOuts = object->getProperty("sampleFadeOuts");
                for (int row = 0; row < 4; ++row)
                {
                    const float start = starts.isArray() && starts.getArray()->size() == 4
                        ? juce::jlimit(0.0f, 0.95f, (float)(double)starts.getArray()->getReference(row)) : 0.0f;
                    const float end = ends.isArray() && ends.getArray()->size() == 4
                        ? juce::jlimit(start + 0.0001f, 1.0f, (float)(double)ends.getArray()->getReference(row)) : 1.0f;
                    startSliders[row].setValue(start, juce::dontSendNotification);
                    endSliders[row].setValue(end, juce::dontSendNotification);
                    sampleStart[(size_t)row].store(start);
                    sampleEnd[(size_t)row].store(end);

                    const bool reverse = reverses.isArray() && reverses.getArray()->size() == 4
                        ? (bool)reverses.getArray()->getReference(row) : false;
                    reverseButtons[row].setToggleState(reverse, juce::dontSendNotification);
                    reverseSample[(size_t)row].store(reverse);

                    const int choke = chokes.isArray() && chokes.getArray()->size() == 4
                        ? juce::jlimit(0, 4, (int)chokes.getArray()->getReference(row)) : 0;
                    chokeGroups[row].setSelectedId(choke + 1, juce::dontSendNotification);
                    chokeGroup[(size_t)row].store(choke);

                    const float fadeIn = fadeIns.isArray() && fadeIns.getArray()->size() == 4
                        ? juce::jlimit(0.0f, 1.0f, (float)(double)fadeIns.getArray()->getReference(row)) : 0.0f;
                    const float fadeOut = fadeOuts.isArray() && fadeOuts.getArray()->size() == 4
                        ? juce::jlimit(0.0f, 2.0f, (float)(double)fadeOuts.getArray()->getReference(row)) : 0.0f;
                    sampleFadeIn[(size_t)row].store(fadeIn);
                    sampleFadeOut[(size_t)row].store(fadeOut);
                }
                const int selectedFadeRow = juce::jlimit(0, 3, sampleSelect.getSelectedId() - 1);
                fadeInSlider.setValue(sampleFadeIn[(size_t)selectedFadeRow].load(), juce::dontSendNotification);
                fadeOutSlider.setValue(sampleFadeOut[(size_t)selectedFadeRow].load(), juce::dontSendNotification);
                const auto env = object->getProperty("envelope");
                if (env.isArray() && env.getArray()->size() == 4)
                {
                    for (int i = 0; i < 4; ++i)
                    {
                        const float maxValue = i == 2 ? 1.0f : 2.0f;
                        const float minValue = i == 2 ? 0.0f : 0.001f;
                        const float value = juce::jlimit(minValue, maxValue,
                            (float)(double)env.getArray()->getReference(i));
                        envelopeSliders[i].setValue(value, juce::dontSendNotification);
                        envelopeValues[(size_t)i].store(value);
                    }
                }

                bool missingSample = false;
                const auto sampleFiles = object->getProperty("sampleFiles");
                for (int row = 0; row < 4; ++row)
                {
                    juce::String path;
                    if (sampleFiles.isArray() && sampleFiles.getArray()->size() == 4)
                        path = sampleFiles.getArray()->getReference(row).toString();

                    if (path.isNotEmpty())
                    {
                        const juce::File sampleFile(path);
                        if (!sampleFile.existsAsFile()
                            || !loadDrumSampleFromFile(row, sampleFile, false))
                        {
                            samplePointers[(size_t)row].store(nullptr);
                            samplePaths[(size_t)row].clear();
                            missingSample = true;
                        }
                    }
                    else
                    {
                        samplePointers[(size_t)row].store(nullptr);
                        samplePaths[(size_t)row].clear();
                    }
                }
                resetSequence.store(true);
                commitPatternHistory();

                status.setText(missingSample
                    ? "Pattern geladen; mindestens ein Sample-Pfad fehlt"
                    : "Pattern geladen: " + file.getFileName(),
                    juce::dontSendNotification);
            });
    }

    void loadDrumSample(int row)
    {
        if (row < 0 || row >= 4)
            return;

        static const char* names[] { "Kick", "Clap", "Hi-Hat", "Snare" };
        auto chooser = std::make_shared<juce::FileChooser>(
            "Audiodatei für " + juce::String(names[row]) + " auswählen",
            juce::File::getSpecialLocation(juce::File::userHomeDirectory),
            "*.wav;*.aif;*.aiff;*.flac");

        chooser->launchAsync(
            juce::FileBrowserComponent::canSelectFiles,
            [this, chooser, row](const juce::FileChooser& fc)
            {
                const auto file = fc.getResult();
                if (file.existsAsFile())
                    loadDrumSampleFromFile(row, file, true);
            });
    }

    bool loadDrumSampleFromFile(int row, const juce::File& file, bool updateStatus)
    {
        if (row < 0 || row >= 4 || !file.existsAsFile())
            return false;

        std::unique_ptr<juce::AudioFormatReader> reader(sampleFormats.createReaderFor(file));
        if (!reader)
        {
            if (updateStatus)
                status.setText("Audiodatei konnte nicht gelesen werden",
                               juce::dontSendNotification);
            return false;
        }

        const auto maxLength = (int64_t)(reader->sampleRate * 30.0);
        const int length = (int)juce::jmin(reader->lengthInSamples, (juce::int64)maxLength);
        const int channels = juce::jlimit(1, 2, (int)reader->numChannels);
        if (length <= 0 || channels <= 0)
        {
            if (updateStatus)
                status.setText("Audiodatei enthält keine Samples",
                               juce::dontSendNotification);
            return false;
        }

        auto data = std::make_unique<SampleData>();
        data->audio.setSize(channels, length);
        data->audio.clear();
        data->sourceSampleRate = reader->sampleRate;
        if (!reader->read(&data->audio, 0, length, 0, true, true))
        {
            if (updateStatus)
                status.setText("Fehler beim Laden des Samples",
                               juce::dontSendNotification);
            return false;
        }

        const auto* rawData = data.get();
        // Alte Puffer bleiben erhalten, da aktive Audio-Voices noch darauf zeigen können.
        sampleStorage.push_back(std::move(data));
        samplePaths[(size_t)row] = file.getFullPathName();
        samplePointers[(size_t)row].store(rawData);

        if (updateStatus)
            status.setText("Sample geladen: " + file.getFileName(),
                           juce::dontSendNotification);
        return true;
    }

    void showPluginEditor()
    {
        const juce::ScopedLock lock(pluginLock);
        if (pluginWindow != nullptr)
        {
            pluginWindow->setVisible(true);
            pluginWindow->toFront(true);
        }
        else
        {
            status.setText("Für das aktuelle Instrument gibt es keinen Editor.",
                           juce::dontSendNotification);
        }
    }

    void unloadPlugin()
    {
        // Den Audio-Callback nur fuer den eigentlichen Besitzwechsel sperren.
        // Editor und Plugin werden danach in sicherer Reihenfolge freigegeben.
        std::unique_ptr<PluginWindow> oldWindow;
        std::unique_ptr<juce::AudioPluginInstance> oldPlugin;
        {
            const juce::ScopedLock lock(pluginLock);
            oldWindow = std::move(pluginWindow);
            oldPlugin = std::move(plugin);
        }

        oldWindow.reset();
        if (oldPlugin)
            oldPlugin->releaseResources();
        oldPlugin.reset();

        // Bereits vorgemerkte Playlist-Note-Offs duerfen nicht in ein
        // spaeter geladenes Instrument uebernommen werden.
        for (auto& laneNotes : playlistPendingNoteOff)
            laneNotes.fill(-1);
        for (auto& laneChannels : playlistPendingNoteOffChannel) laneChannels.fill(1);

        loadButton.setButtonText("VST3 INSTRUMENT");
        loadButton.setTooltip("Instrument laden oder das aktuelle VST3-Instrument entladen");
        status.setText("VST3-Instrument entladen – interne Drum-Engine aktiv",
                       juce::dontSendNotification);
    }

    void scanVST3Bundles(const juce::File& directory,
                         juce::OwnedArray<juce::PluginDescription>& descriptions,
                         int depth = 0)
    {
        // VST3 unter Linux liegt normalerweise als .vst3-Bundle vor.
        // Ein gewaehlter Plugin-Stammordner kann mehrere Ebenen enthalten.
        if (!directory.isDirectory() || depth > 12)
            return;

        if (directory.getFileExtension().equalsIgnoreCase(".vst3"))
        {
            // Erst lokal sammeln und danach anhand der Plugin-Identitaet
            // zusammenfuehren. So erscheinen Symlink-/Alias-Pfade nicht doppelt.
            juce::OwnedArray<juce::PluginDescription> foundInBundle;
            for (int i = 0; i < formats.getNumFormats(); ++i)
            {
                auto* format = formats.getFormat(i);
                if (format != nullptr
                    && format->getName().containsIgnoreCase("VST3"))
                    format->findAllTypesForFile(
                        foundInBundle, directory.getFullPathName());
            }

            for (int found = 0; found < foundInBundle.size(); ++found)
            {
                const auto* candidate = foundInBundle.getUnchecked(found);
                if (candidate == nullptr)
                    continue;

                // Dieser Browser laedt MIDI-Instrumente. Effekt-Plugins
                // koennen hier nicht sinnvoll mit MIDI-Noten angesteuert werden.
                if (!candidate->isInstrument)
                    continue;

                bool alreadyListed = false;
                for (int existing = 0; existing < descriptions.size(); ++existing)
                {
                    const auto* current = descriptions.getUnchecked(existing);
                    if (current != nullptr
                        && current->pluginFormatName == candidate->pluginFormatName
                        && current->fileOrIdentifier == candidate->fileOrIdentifier
                        && current->uniqueId == candidate->uniqueId)
                    {
                        alreadyListed = true;
                        break;
                    }
                }

                if (!alreadyListed)
                    descriptions.add(new juce::PluginDescription(*candidate));
            }
            return; // Bundle-Inhalt nicht nochmals als Plugin-Verzeichnis scannen.
        }

        juce::Array<juce::File> children;
        directory.findChildFiles(children, juce::File::findFilesAndDirectories, false);
        for (const auto& child : children)
        {
            if (child.isDirectory())
                scanVST3Bundles(child, descriptions, depth + 1);
        }
    }

    void loadPlugin()
    {
        auto chooser = std::make_shared<juce::FileChooser>(
            "VST3-Instrumentenordner auswählen",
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
                        "Bitte einen VST3-Ordner auswählen",
                        juce::dontSendNotification);
                    return;
                }

                auto descriptions = std::make_shared<juce::OwnedArray<juce::PluginDescription>>();

                // Gewaehlten Ordner durchsuchen und zusaetzlich die ueblichen
                // Linux-VST3-Systempfade beruecksichtigen. Die Scan-Funktion
                // dedupliziert identische Plugin-IDs ueber alle Wurzeln hinweg.
                scanVST3Bundles(file, *descriptions);
                const auto home = juce::File::getSpecialLocation(
                    juce::File::userHomeDirectory);
                juce::Array<juce::File> standardRoots;
                standardRoots.add(juce::File("/usr/lib/vst3"));
                standardRoots.add(juce::File("/usr/lib64/vst3"));
                standardRoots.add(juce::File("/usr/local/lib/vst3"));
                standardRoots.add(juce::File("/usr/lib/x86_64-linux-gnu/vst3"));
                standardRoots.add(juce::File("/usr/lib/aarch64-linux-gnu/vst3"));
                standardRoots.add(juce::File("/usr/lib/flatpak/exports/lib/vst3"));
                standardRoots.add(juce::File("/var/lib/flatpak/exports/lib/vst3"));
                standardRoots.add(home.getChildFile(".vst3"));
                standardRoots.add(home.getChildFile(".local/share/vst3"));
                standardRoots.add(home.getChildFile(".local/share/flatpak/exports/lib/vst3"));
                for (const auto& root : standardRoots)
                {
                    if (root.isDirectory()
                        && !root.getFullPathName().equalsIgnoreCase(file.getFullPathName()))
                        scanVST3Bundles(root, *descriptions);
                }

                // Eine reproduzierbare Reihenfolge erleichtert das Finden
                // eines Instruments in grossen Plugin-Sammlungen.
                std::sort(descriptions->begin(), descriptions->end(),
                    [](const juce::PluginDescription* a,
                       const juce::PluginDescription* b)
                    {
                        if (a == nullptr) return false;
                        if (b == nullptr) return true;
                        const int manufacturerOrder =
                            a->manufacturerName.compareIgnoreCase(b->manufacturerName);
                        if (manufacturerOrder != 0)
                            return manufacturerOrder < 0;
                        return a->name.compareIgnoreCase(b->name) < 0;
                    });

                if (descriptions->isEmpty())
                {
                    status.setText(
                        "Kein VST3-Instrument gefunden",
                        juce::dontSendNotification);
                    return;
                }

                if (descriptions->size() == 1)
                {
                    createPluginFromDescription(*descriptions->getFirst());
                    return;
                }

                juce::PopupMenu pluginMenu;
                juce::String currentManufacturer;
                for (int index = 0; index < descriptions->size(); ++index)
                {
                    const auto* description = descriptions->getUnchecked(index);
                    if (description == nullptr)
                        continue;

                    const juce::String manufacturer =
                        description->manufacturerName.isNotEmpty()
                            ? description->manufacturerName
                            : "Unbekannter Hersteller";

                    // Hersteller als Abschnittsueberschrift gruppieren.
                    // Die Item-IDs bleiben globale Indizes, damit die Auswahl
                    // weiterhin exakt auf die Description im gemeinsamen Array zeigt.
                    if (manufacturer != currentManufacturer)
                    {
                        currentManufacturer = manufacturer;
                        pluginMenu.addSectionHeader(currentManufacturer);
                    }

                    pluginMenu.addItem(index + 1, description->name);
                }

                status.setText(
                    juce::String(descriptions->size())
                        + " eindeutige VST3-Instrumente gefunden – Auswahl öffnen",
                    juce::dontSendNotification);

                pluginMenu.showMenuAsync(juce::PopupMenu::Options(),
                    [this, descriptions](int selectedId)
                    {
                        if (selectedId <= 0 || selectedId > descriptions->size())
                            return;

                        const auto* selected = descriptions->getUnchecked(selectedId - 1);
                        if (selected != nullptr)
                            createPluginFromDescription(*selected);
                    });
            });
    }

    void createPluginFromDescription(const juce::PluginDescription& description)
    {
        juce::String error;
        auto instance = formats.createPluginInstance(
            description, sampleRate, blockSize, error);

        if (!instance)
        {
            status.setText(
                "Plugin-Fehler: " + error,
                juce::dontSendNotification);
            return;
        }

        // Die neue Instanz wird vorbereitet, bevor sie fuer den Audio-Thread
        // sichtbar wird. So muss der Callback waehrend prepareToPlay nicht warten.
        instance->prepareToPlay(sampleRate, blockSize);

        std::unique_ptr<PluginWindow> newWindow;
        if (instance->hasEditor())
        {
            auto* editor = instance->createEditor();
            if (editor != nullptr)
                newWindow = std::make_unique<PluginWindow>(editor);
        }

        std::unique_ptr<PluginWindow> oldWindow;
        std::unique_ptr<juce::AudioPluginInstance> oldPlugin;
        {
            const juce::ScopedLock lock(pluginLock);
            oldWindow = std::move(pluginWindow);
            oldPlugin = std::move(plugin);
            plugin = std::move(instance);
            pluginWindow = std::move(newWindow);
        }

        // Erst den alten Editor zerstoeren, dann seine Plugin-Instanz freigeben.
        oldWindow.reset();
        if (oldPlugin)
            oldPlugin->releaseResources();
        oldPlugin.reset();

        const juce::String displayName = description.name.length() > 13
            ? description.name.substring(0, 12) + "…"
            : description.name;
        loadButton.setButtonText("VST3: " + displayName);
        loadButton.setTooltip(
            "Aktuelles Instrument: " + description.name
            + (description.manufacturerName.isNotEmpty()
                ? " | Hersteller: " + description.manufacturerName : juce::String())
            + "\nKlicken: Instrument wechseln, Editor anzeigen oder entladen");

        status.setText(
            "VST3-Instrument geladen: " + description.name,
            juce::dontSendNotification);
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
        centreWithSize(1440, 1530);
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
        return "2.67.0";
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
