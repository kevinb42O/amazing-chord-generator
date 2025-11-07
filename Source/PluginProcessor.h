#pragma once

#include <JuceHeader.h>
#include "ChordEngine.h"

class AmazingChordGeneratorProcessor : public juce::AudioProcessor
{
public:
    AmazingChordGeneratorProcessor();
    ~AmazingChordGeneratorProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Parameters
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState parameters;
    
    ChordEngine& getChordEngine() { return chordEngine_; }

private:
    ChordEngine chordEngine_;
    std::vector<int> lastChordNotes_;
    
    // Parameter IDs
    static constexpr const char* PARAM_KEY = "key";
    static constexpr const char* PARAM_SCALE = "scale";
    static constexpr const char* PARAM_COMPLEXITY = "complexity";
    static constexpr const char* PARAM_STYLE = "style";
    static constexpr const char* PARAM_VOICING = "voicing";
    static constexpr const char* PARAM_OCTAVE = "octave";

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AmazingChordGeneratorProcessor)
};
