#include "PluginProcessor.h"
#include "PluginEditor.h"

AmazingChordGeneratorProcessor::AmazingChordGeneratorProcessor()
    : AudioProcessor(BusesProperties()
                     .withInput("Input", juce::AudioChannelSet::stereo(), false)
                     .withOutput("Output", juce::AudioChannelSet::stereo(), false)),
      parameters(*this, nullptr, juce::Identifier("AmazingChordGen"), createParameterLayout())
{
    // Link parameters to chord engine
    parameters.addParameterListener(PARAM_KEY, this);
    parameters.addParameterListener(PARAM_SCALE, this);
    parameters.addParameterListener(PARAM_COMPLEXITY, this);
    parameters.addParameterListener(PARAM_STYLE, this);
    parameters.addParameterListener(PARAM_VOICING, this);
    parameters.addParameterListener(PARAM_OCTAVE, this);
}

AmazingChordGeneratorProcessor::~AmazingChordGeneratorProcessor()
{
}

juce::AudioProcessorValueTreeState::ParameterLayout AmazingChordGeneratorProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<juce::AudioParameterInt>(
        PARAM_KEY, "Key", 0, 11, 0));
    
    params.push_back(std::make_unique<juce::AudioParameterInt>(
        PARAM_SCALE, "Scale", 0, static_cast<int>(ChordEngine::Scale::COUNT) - 1, 0));
    
    params.push_back(std::make_unique<juce::AudioParameterInt>(
        PARAM_COMPLEXITY, "Complexity", 0, 4, 2));
    
    params.push_back(std::make_unique<juce::AudioParameterInt>(
        PARAM_STYLE, "Style", 0, static_cast<int>(ChordEngine::ProgressionStyle::COUNT) - 1, 0));
    
    params.push_back(std::make_unique<juce::AudioParameterInt>(
        PARAM_VOICING, "Voicing", 0, static_cast<int>(ChordEngine::Voicing::COUNT) - 1, 1));
    
    params.push_back(std::make_unique<juce::AudioParameterInt>(
        PARAM_OCTAVE, "Octave", 1, 7, 4));

    return { params.begin(), params.end() };
}

const juce::String AmazingChordGeneratorProcessor::getName() const
{
    return JucePlugin_Name;
}

bool AmazingChordGeneratorProcessor::acceptsMidi() const
{
    return true;
}

bool AmazingChordGeneratorProcessor::producesMidi() const
{
    return true;
}

bool AmazingChordGeneratorProcessor::isMidiEffect() const
{
    return true;
}

double AmazingChordGeneratorProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int AmazingChordGeneratorProcessor::getNumPrograms()
{
    return 1;
}

int AmazingChordGeneratorProcessor::getCurrentProgram()
{
    return 0;
}

void AmazingChordGeneratorProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String AmazingChordGeneratorProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void AmazingChordGeneratorProcessor::changeProgramName(int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

void AmazingChordGeneratorProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(sampleRate, samplesPerBlock);
}

void AmazingChordGeneratorProcessor::releaseResources()
{
}

bool AmazingChordGeneratorProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    juce::ignoreUnused(layouts);
    return true;
}

void AmazingChordGeneratorProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    buffer.clear();
    
    // Update chord engine with current parameters
    chordEngine_.setKey(parameters.getRawParameterValue(PARAM_KEY)->load());
    chordEngine_.setScale(static_cast<ChordEngine::Scale>(parameters.getRawParameterValue(PARAM_SCALE)->load()));
    chordEngine_.setComplexity(parameters.getRawParameterValue(PARAM_COMPLEXITY)->load());
    chordEngine_.setProgressionStyle(static_cast<ChordEngine::ProgressionStyle>(parameters.getRawParameterValue(PARAM_STYLE)->load()));
    chordEngine_.setVoicing(static_cast<ChordEngine::Voicing>(parameters.getRawParameterValue(PARAM_VOICING)->load()));
    chordEngine_.setBaseOctave(parameters.getRawParameterValue(PARAM_OCTAVE)->load());
    
    juce::MidiBuffer processedMidi;
    
    for (const auto metadata : midiMessages)
    {
        auto message = metadata.getMessage();
        
        if (message.isNoteOn())
        {
            // Stop previous chord
            for (int note : lastChordNotes_)
            {
                processedMidi.addEvent(juce::MidiMessage::noteOff(message.getChannel(), note),
                                     metadata.samplePosition);
            }
            
            // Generate new chord
            auto chordNotes = chordEngine_.getNextChord();
            lastChordNotes_ = chordNotes;
            
            // Send chord note-ons
            for (int note : chordNotes)
            {
                processedMidi.addEvent(juce::MidiMessage::noteOn(message.getChannel(), note, message.getVelocity()),
                                     metadata.samplePosition);
            }
        }
        else if (message.isNoteOff())
        {
            // Send note-offs for all chord notes
            for (int note : lastChordNotes_)
            {
                processedMidi.addEvent(juce::MidiMessage::noteOff(message.getChannel(), note),
                                     metadata.samplePosition);
            }
            lastChordNotes_.clear();
        }
        else
        {
            // Pass through other MIDI messages
            processedMidi.addEvent(message, metadata.samplePosition);
        }
    }
    
    midiMessages.swapWith(processedMidi);
}

bool AmazingChordGeneratorProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* AmazingChordGeneratorProcessor::createEditor()
{
    return new AmazingChordGeneratorEditor(*this);
}

void AmazingChordGeneratorProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void AmazingChordGeneratorProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AmazingChordGeneratorProcessor();
}
