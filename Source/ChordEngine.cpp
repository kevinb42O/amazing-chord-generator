#include "ChordEngine.h"

// Scale intervals (semitones from root)
const std::array<std::vector<int>, 6> ChordEngine::scaleIntervals_ = {{
    {0, 2, 4, 5, 7, 9, 11},     // Major
    {0, 2, 3, 5, 7, 8, 10},     // Minor
    {0, 2, 3, 5, 7, 9, 10},     // Dorian
    {0, 2, 4, 5, 7, 9, 10},     // Mixolydian
    {0, 1, 3, 5, 7, 8, 10},     // Phrygian
    {0, 2, 4, 6, 7, 9, 11}      // Lydian
}};

// Progression patterns (scale degrees)
const std::array<std::vector<std::vector<int>>, 6> ChordEngine::progressions_ = {{
    // Pop
    {{0, 3, 5, 4}, {0, 5, 3, 4}, {5, 3, 0, 4}, {0, 4, 5, 3}},
    // Jazz
    {{1, 4, 0, 3}, {0, 5, 1, 4}, {3, 6, 1, 4}, {0, 2, 4, 6, 1, 4, 0}},
    // Cinematic
    {{0, 5, 3, 1}, {5, 3, 1, 4}, {0, 2, 5, 3}, {0, 3, 6, 4}},
    // EDM
    {{0, 4, 5, 3}, {0, 6, 3, 4}, {5, 3, 4, 0}, {0, 0, 5, 5, 3, 3, 4, 4}},
    // Classical
    {{0, 3, 4, 0}, {0, 1, 4, 0}, {0, 5, 1, 4, 0}, {0, 2, 5, 0}},
    // Random (generated dynamically)
    {}
}};

const std::array<juce::String, 7> ChordEngine::chordQualitiesMajor_ = {
    "maj7", "min7", "min7", "maj7", "7", "min7", "min7b5"
};

const std::array<juce::String, 7> ChordEngine::chordQualitiesMinor_ = {
    "min7", "min7b5", "maj7", "min7", "min7", "maj7", "7"
};

const std::array<juce::String, 12> ChordEngine::noteNames_ = {
    "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"
};

ChordEngine::ChordEngine()
{
    random_.setSeedRandomly();
    generateNewProgression();
}

void ChordEngine::setKey(int key)
{
    key_ = juce::jlimit(0, 11, key);
}

void ChordEngine::setScale(Scale scale)
{
    scale_ = scale;
}

void ChordEngine::setComplexity(int complexity)
{
    complexity_ = juce::jlimit(0, 4, complexity);
}

void ChordEngine::setProgressionStyle(ProgressionStyle style)
{
    style_ = style;
}

void ChordEngine::setVoicing(Voicing voicing)
{
    voicing_ = voicing;
}

void ChordEngine::setBaseOctave(int octave)
{
    baseOctave_ = juce::jlimit(1, 7, octave);
}

std::vector<int> ChordEngine::getScaleNotes() const
{
    const auto& intervals = scaleIntervals_[static_cast<int>(scale_)];
    std::vector<int> notes;
    
    for (int interval : intervals)
    {
        notes.push_back((key_ + interval) % 12);
    }
    
    return notes;
}

std::vector<int> ChordEngine::buildChord(int scaleDegree)
{
    auto scaleNotes = getScaleNotes();
    std::vector<int> chordNotes;
    
    int rootIdx = scaleDegree % 7;
    int rootNote = scaleNotes[rootIdx];
    
    // Determine chord quality
    juce::String quality;
    if (scale_ == Scale::Minor)
        quality = chordQualitiesMinor_[rootIdx];
    else
        quality = chordQualitiesMajor_[rootIdx];
    
    // Build chord tones
    chordNotes.push_back(rootNote);
    
    // Third
    int thirdIdx = (scaleDegree + 2) % 7;
    int thirdNote = scaleNotes[thirdIdx];
    if (quality.contains("min") || quality.contains("dim"))
    {
        int interval = (thirdNote - rootNote + 12) % 12;
        if (interval == 4) // Major third, make minor
            thirdNote = (thirdNote - 1 + 12) % 12;
    }
    chordNotes.push_back(thirdNote);
    
    // Fifth
    int fifthIdx = (scaleDegree + 4) % 7;
    int fifthNote = scaleNotes[fifthIdx];
    if (quality.contains("b5") || quality.contains("dim"))
    {
        int interval = (fifthNote - rootNote + 12) % 12;
        if (interval == 7) // Perfect fifth, make diminished
            fifthNote = (fifthNote - 1 + 12) % 12;
    }
    chordNotes.push_back(fifthNote);
    
    // Seventh (if complexity >= 1)
    if (complexity_ >= 1)
    {
        int seventhIdx = (scaleDegree + 6) % 7;
        int seventhNote = scaleNotes[seventhIdx];
        if (quality.contains("7") && !quality.contains("maj7"))
        {
            int interval = (seventhNote - rootNote + 12) % 12;
            if (interval == 11) // Major seventh, make minor
                seventhNote = (seventhNote - 1 + 12) % 12;
        }
        chordNotes.push_back(seventhNote);
    }
    
    // Ninth (if complexity >= 3)
    if (complexity_ >= 3)
    {
        int ninthIdx = (scaleDegree + 1) % 7;
        chordNotes.push_back(scaleNotes[ninthIdx]);
    }
    
    // Eleventh/Thirteenth (if complexity >= 4)
    if (complexity_ >= 4)
    {
        int extIdx = random_.nextBool() ? (scaleDegree + 3) % 7 : (scaleDegree + 5) % 7;
        chordNotes.push_back(scaleNotes[extIdx]);
    }
    
    // Apply voicing
    return applyVoicing(chordNotes, baseOctave_);
}

std::vector<int> ChordEngine::applyVoicing(const std::vector<int>& notes, int octave) const
{
    std::vector<int> voiced;
    int baseMidi = octave * 12 + 12; // MIDI note for C at given octave
    
    switch (voicing_)
    {
        case Voicing::Close:
        {
            int currentOctave = baseMidi;
            for (int note : notes)
            {
                int midiNote = currentOctave + note;
                if (!voiced.empty() && midiNote <= voiced.back())
                {
                    midiNote += 12;
                    currentOctave += 12;
                }
                voiced.push_back(midiNote);
            }
            break;
        }
        
        case Voicing::Open:
        {
            int octaveSpread = 2;
            for (size_t i = 0; i < notes.size(); ++i)
            {
                int octaveOffset = (i * octaveSpread * 12) / notes.size();
                voiced.push_back(baseMidi + notes[i] + octaveOffset);
            }
            break;
        }
        
        case Voicing::Drop2:
        {
            int currentOctave = baseMidi;
            for (int note : notes)
            {
                int midiNote = currentOctave + note;
                if (!voiced.empty() && midiNote <= voiced.back())
                {
                    midiNote += 12;
                    currentOctave += 12;
                }
                voiced.push_back(midiNote);
            }
            if (voiced.size() >= 2)
            {
                voiced[voiced.size() - 2] -= 12;
                std::sort(voiced.begin(), voiced.end());
            }
            break;
        }
        
        case Voicing::Spread:
        {
            for (size_t i = 0; i < notes.size(); ++i)
            {
                int octaveOffset = i * 7; // Spread by fifths
                voiced.push_back(baseMidi + notes[i] + octaveOffset);
            }
            break;
        }
        
        default:
            break;
    }
    
    return voiced;
}

std::vector<int> ChordEngine::getNextChord()
{
    if (currentProgression_.empty())
        generateNewProgression();
    
    int scaleDegree = currentProgression_[progressionIndex_];
    auto chord = buildChord(scaleDegree);
    
    progressionIndex_ = (progressionIndex_ + 1) % currentProgression_.size();
    
    return chord;
}

void ChordEngine::generateNewProgression()
{
    if (style_ == ProgressionStyle::Random)
    {
        // Generate random but musical progression
        int length = random_.nextInt(juce::Range<int>(4, 9));
        currentProgression_.clear();
        
        for (int i = 0; i < length; ++i)
        {
            if (i == length - 1)
            {
                // Last chord often resolves to I
                currentProgression_.push_back(random_.nextFloat() > 0.3f ? 0 : random_.nextInt(7));
            }
            else
            {
                // Weighted random (favor I, IV, V)
                float r = random_.nextFloat();
                if (r < 0.3f) currentProgression_.push_back(0);      // I
                else if (r < 0.5f) currentProgression_.push_back(3); // IV
                else if (r < 0.7f) currentProgression_.push_back(4); // V
                else currentProgression_.push_back(random_.nextInt(7));
            }
        }
    }
    else
    {
        const auto& styleProgressions = progressions_[static_cast<int>(style_)];
        if (!styleProgressions.empty())
        {
            int idx = random_.nextInt(styleProgressions.size());
            currentProgression_ = styleProgressions[idx];
        }
    }
    
    progressionIndex_ = 0;
}

juce::String ChordEngine::getCurrentChordName() const
{
    if (currentProgression_.empty())
        return "None";
    
    int scaleDegree = currentProgression_[progressionIndex_];
    auto scaleNotes = getScaleNotes();
    int rootNote = scaleNotes[scaleDegree % 7];
    
    juce::String quality;
    if (scale_ == Scale::Minor)
        quality = chordQualitiesMinor_[scaleDegree % 7];
    else
        quality = chordQualitiesMajor_[scaleDegree % 7];
    
    return noteNames_[rootNote] + quality;
}

juce::String ChordEngine::getProgressionString() const
{
    juce::String result;
    
    for (size_t i = 0; i < currentProgression_.size(); ++i)
    {
        int degree = currentProgression_[i];
        auto scaleNotes = getScaleNotes();
        int rootNote = scaleNotes[degree % 7];
        
        juce::String quality;
        if (scale_ == Scale::Minor)
            quality = chordQualitiesMinor_[degree % 7];
        else
            quality = chordQualitiesMajor_[degree % 7];
        
        result += noteNames_[rootNote] + quality;
        if (i < currentProgression_.size() - 1)
            result += " → ";
    }
    
    return result;
}
