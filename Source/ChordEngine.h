#pragma once

#include <JuceHeader.h>
#include <vector>
#include <array>

/**
 * Chord Generation Engine
 * Handles all music theory and chord generation logic
 */
class ChordEngine
{
public:
    ChordEngine();
    
    // Musical parameters
    enum class Scale
    {
        Major = 0,
        Minor,
        Dorian,
        Mixolydian,
        Phrygian,
        Lydian,
        COUNT
    };
    
    enum class ProgressionStyle
    {
        Pop = 0,
        Jazz,
        Cinematic,
        EDM,
        Classical,
        Random,
        COUNT
    };
    
    enum class Voicing
    {
        Close = 0,
        Open,
        Drop2,
        Spread,
        COUNT
    };
    
    // Setters
    void setKey(int key);                           // 0-11 (C to B)
    void setScale(Scale scale);
    void setComplexity(int complexity);             // 0-4
    void setProgressionStyle(ProgressionStyle style);
    void setVoicing(Voicing voicing);
    void setBaseOctave(int octave);                 // 1-7
    
    // Chord generation
    std::vector<int> getNextChord();
    void generateNewProgression();
    std::vector<int> buildChord(int scaleDegree);
    
    // Getters
    juce::String getCurrentChordName() const;
    juce::String getProgressionString() const;
    
private:
    // Parameters
    int key_ = 0;                       // C
    Scale scale_ = Scale::Major;
    int complexity_ = 2;                // Medium
    ProgressionStyle style_ = ProgressionStyle::Pop;
    Voicing voicing_ = Voicing::Open;
    int baseOctave_ = 4;
    
    // Current progression state
    std::vector<int> currentProgression_;
    int progressionIndex_ = 0;
    
    // Music theory data
    static const std::array<std::vector<int>, 6> scaleIntervals_;
    static const std::array<std::vector<std::vector<int>>, 6> progressions_;
    static const std::array<juce::String, 7> chordQualitiesMajor_;
    static const std::array<juce::String, 7> chordQualitiesMinor_;
    static const std::array<juce::String, 12> noteNames_;
    
    // Helper methods
    std::vector<int> getScaleNotes() const;
    std::vector<int> applyVoicing(const std::vector<int>& notes, int octave) const;
    int getChordQualityInterval(int scaleDegree, const juce::String& quality, int noteIndex) const;
    
    juce::Random random_;
};
