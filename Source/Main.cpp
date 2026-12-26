#include "ToneEngine.h"

class MainComponent : public juce::Component, private juce::Timer
{
public:
    MainComponent()
    {
        startupError = devices.initialiseWithDefaultDevices (0, 2);
        player.setSource (&engine);
        devices.addAudioCallback (&player);

        button.setClickingTogglesState (true);
        button.onClick = [this]
        {
            const bool on = button.getToggleState();
            engine.setPlaying (on);
            button.setButtonText (on ? "Stop tone" : "Play tone");
        };
        addAndMakeVisible (button);
        addAndMakeVisible (status);
        status.setJustificationType (juce::Justification::centred);
        status.setColour (juce::Label::textColourId, juce::Colours::black);

        setSize (600, 400);
        startTimerHz (4);
    }

    ~MainComponent() override
    {
        devices.removeAudioCallback (&player);
        player.setSource (nullptr);
    }

    void paint (juce::Graphics& g) override { g.fillAll (juce::Colour (0xffece9d8)); }

    void resized() override
    {
        auto area = getLocalBounds().reduced (48);
        button.setBounds (area.removeFromTop (80));
        status.setBounds (area);
    }

private:
    void timerCallback() override
    {
        juce::String text = startupError;
        if (auto* d = devices.getCurrentAudioDevice())
        {
            const int xruns = devices.getXRunCount();
            text << "\n" << d->getName()
                 << "\nSample rate: " << d->getCurrentSampleRate()
                 << "\nBuffer: " << d->getCurrentBufferSizeSamples()
                 << "\nAudio load: " << juce::String (devices.getCpuUsage() * 100.0, 1) << "%"
                 << "\nDropouts: " << (xruns < 0 ? juce::String ("not reported") : juce::String (xruns));
        }
        else
            text << "\nNo audio device";

        status.setText (text, juce::dontSendNotification);
    }

    juce::AudioDeviceManager devices;
    ToneEngine engine;
    juce::AudioSourcePlayer player;
    juce::TextButton button { "Play tone" };
    juce::Label status;
    juce::String startupError;
};

class MainWindow : public juce::DocumentWindow
{
public:
    MainWindow() : DocumentWindow ("Nitro DAW", juce::Colours::black, allButtons)
    {
        setUsingNativeTitleBar (true);
        setContentOwned (new MainComponent(), true);
       #if JUCE_IOS
        setFullScreen (true);
       #else
        setResizable (true, false);
        centreWithSize (getWidth(), getHeight());
       #endif
        setVisible (true);
    }
    void closeButtonPressed() override { juce::JUCEApplication::getInstance()->systemRequestedQuit(); }
};

class NitroApp : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override    { return "Nitro DAW"; }
    const juce::String getApplicationVersion() override { return "0.1.0"; }
    void initialise (const juce::String&) override      { window = std::make_unique<MainWindow>(); }
    void shutdown() override                            { window = nullptr; }
private:
    std::unique_ptr<MainWindow> window;
};

START_JUCE_APPLICATION (NitroApp)
