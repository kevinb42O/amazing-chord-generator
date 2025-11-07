#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class AmazingChordGeneratorEditor : public juce::AudioProcessorEditor,
                                     private juce::Timer
{
public:
    AmazingChordGeneratorEditor(AmazingChordGeneratorProcessor&);
    ~AmazingChordGeneratorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;

private:
    AmazingChordGeneratorProcessor& audioProcessor;
    
    // UI Components
    juce::ComboBox keySelector;
    juce::ComboBox scaleSelector;
    juce::Slider complexitySlider;
    juce::ComboBox styleSelector;
    juce::ComboBox voicingSelector;
    juce::Slider octaveSlider;
    juce::TextButton generateButton;
    
    juce::Label keyLabel, scaleLabel, complexityLabel, styleLabel, voicingLabel, octaveLabel;
    juce::Label currentChordLabel;
    juce::Label progressionLabel;
    
    // Parameter attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> keyAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> scaleAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> complexityAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> styleAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> voicingAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> octaveAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AmazingChordGeneratorEditor)
};
