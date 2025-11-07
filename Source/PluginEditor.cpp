#include "PluginEditor.h"

AmazingChordGeneratorEditor::AmazingChordGeneratorEditor(AmazingChordGeneratorProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(600, 500);
    
    // Key selector
    addAndMakeVisible(keyLabel);
    keyLabel.setText("Key", juce::dontSendNotification);
    keyLabel.setJustificationType(juce::Justification::centred);
    
    addAndMakeVisible(keySelector);
    keySelector.addItemList({"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}, 1);
    keyAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        audioProcessor.parameters, "key", keySelector);
    
    // Scale selector
    addAndMakeVisible(scaleLabel);
    scaleLabel.setText("Scale", juce::dontSendNotification);
    scaleLabel.setJustificationType(juce::Justification::centred);
    
    addAndMakeVisible(scaleSelector);
    scaleSelector.addItemList({"Major", "Minor", "Dorian", "Mixolydian", "Phrygian", "Lydian"}, 1);
    scaleAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        audioProcessor.parameters, "scale", scaleSelector);
    
    // Complexity slider
    addAndMakeVisible(complexityLabel);
    complexityLabel.setText("Complexity", juce::dontSendNotification);
    complexityLabel.setJustificationType(juce::Justification::centred);
    
    addAndMakeVisible(complexitySlider);
    complexitySlider.setSliderStyle(juce::Slider::LinearHorizontal);
    complexitySlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 50, 20);
    complexitySlider.setRange(0, 4, 1);
    complexityAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "complexity", complexitySlider);
    
    // Style selector
    addAndMakeVisible(styleLabel);
    styleLabel.setText("Style", juce::dontSendNotification);
    styleLabel.setJustificationType(juce::Justification::centred);
    
    addAndMakeVisible(styleSelector);
    styleSelector.addItemList({"Pop", "Jazz", "Cinematic", "EDM", "Classical", "Random"}, 1);
    styleAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        audioProcessor.parameters, "style", styleSelector);
    
    // Voicing selector
    addAndMakeVisible(voicingLabel);
    voicingLabel.setText("Voicing", juce::dontSendNotification);
    voicingLabel.setJustificationType(juce::Justification::centred);
    
    addAndMakeVisible(voicingSelector);
    voicingSelector.addItemList({"Close", "Open", "Drop 2", "Spread"}, 1);
    voicingAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        audioProcessor.parameters, "voicing", voicingSelector);
    
    // Octave slider
    addAndMakeVisible(octaveLabel);
    octaveLabel.setText("Octave", juce::dontSendNotification);
    octaveLabel.setJustificationType(juce::Justification::centred);
    
    addAndMakeVisible(octaveSlider);
    octaveSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    octaveSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 50, 20);
    octaveSlider.setRange(1, 7, 1);
    octaveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "octave", octaveSlider);
    
    // Generate button
    addAndMakeVisible(generateButton);
    generateButton.setButtonText("Generate New Progression");
    generateButton.onClick = [this]()
    {
        audioProcessor.getChordEngine().generateNewProgression();
    };
    
    // Current chord display
    addAndMakeVisible(currentChordLabel);
    currentChordLabel.setJustificationType(juce::Justification::centred);
    currentChordLabel.setFont(juce::Font(24.0f, juce::Font::bold));
    
    // Progression display
    addAndMakeVisible(progressionLabel);
    progressionLabel.setJustificationType(juce::Justification::centred);
    progressionLabel.setFont(juce::Font(14.0f));
    
    startTimerHz(10); // Update display 10 times per second
}

AmazingChordGeneratorEditor::~AmazingChordGeneratorEditor()
{
}

void AmazingChordGeneratorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff1a1a2e));
    
    // Title
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(28.0f, juce::Font::bold));
    g.drawText("Amazing Chord Generator", 0, 10, getWidth(), 40, juce::Justification::centred);
    
    // Subtitle
    g.setFont(juce::Font(14.0f));
    g.setColour(juce::Colour(0xff16c79a));
    g.drawText("Press any key → Get amazing chords!", 0, 45, getWidth(), 20, juce::Justification::centred);
    
    // Section backgrounds
    g.setColour(juce::Colour(0xff16213e));
    g.fillRoundedRectangle(20, 80, getWidth() - 40, 180, 10);
    g.fillRoundedRectangle(20, 280, getWidth() - 40, 180, 10);
}

void AmazingChordGeneratorEditor::resized()
{
    auto bounds = getLocalBounds();
    bounds.removeFromTop(70);
    
    // Controls section
    auto controlsArea = bounds.removeFromTop(200);
    controlsArea.reduce(40, 20);
    
    int rowHeight = 60;
    
    // Row 1: Key & Scale
    auto row1 = controlsArea.removeFromTop(rowHeight);
    {
        auto keyArea = row1.removeFromLeft(getWidth() / 2 - 60);
        keyLabel.setBounds(keyArea.removeFromTop(20));
        keySelector.setBounds(keyArea.reduced(20, 0));
        
        auto scaleArea = row1.removeFromRight(getWidth() / 2 - 60);
        scaleLabel.setBounds(scaleArea.removeFromTop(20));
        scaleSelector.setBounds(scaleArea.reduced(20, 0));
    }
    
    // Row 2: Complexity & Style
    auto row2 = controlsArea.removeFromTop(rowHeight);
    {
        auto complexityArea = row2.removeFromLeft(getWidth() / 2 - 60);
        complexityLabel.setBounds(complexityArea.removeFromTop(20));
        complexitySlider.setBounds(complexityArea.reduced(20, 0));
        
        auto styleArea = row2.removeFromRight(getWidth() / 2 - 60);
        styleLabel.setBounds(styleArea.removeFromTop(20));
        styleSelector.setBounds(styleArea.reduced(20, 0));
    }
    
    // Row 3: Voicing & Octave
    auto row3 = controlsArea.removeFromTop(rowHeight);
    {
        auto voicingArea = row3.removeFromLeft(getWidth() / 2 - 60);
        voicingLabel.setBounds(voicingArea.removeFromTop(20));
        voicingSelector.setBounds(voicingArea.reduced(20, 0));
        
        auto octaveArea = row3.removeFromRight(getWidth() / 2 - 60);
        octaveLabel.setBounds(octaveArea.removeFromTop(20));
        octaveSlider.setBounds(octaveArea.reduced(20, 0));
    }
    
    // Display section
    auto displayArea = bounds;
    displayArea.reduce(40, 20);
    
    generateButton.setBounds(displayArea.removeFromTop(40).reduced(100, 0));
    displayArea.removeFromTop(20);
    
    currentChordLabel.setBounds(displayArea.removeFromTop(40));
    displayArea.removeFromTop(10);
    progressionLabel.setBounds(displayArea.removeFromTop(80));
}

void AmazingChordGeneratorEditor::timerCallback()
{
    // Update current chord display
    currentChordLabel.setText("Current: " + audioProcessor.getChordEngine().getCurrentChordName(),
                            juce::dontSendNotification);
    
    // Update progression display
    progressionLabel.setText(audioProcessor.getChordEngine().getProgressionString(),
                           juce::dontSendNotification);
}
