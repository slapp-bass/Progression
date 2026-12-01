#include "MidiConvert.h"

#include "MidiFile.h"
#include "Chord.h"
#include "Note.h"
#include <vector>
#include "Instruments.h"
#include <string>

namespace cnv{
    MidiConvert::MidiConvert(){
        tpq = 480;
        timePos = 0;
        metatrack = 0;
        tempo = 120.0;
        midifile.addTrack();

        midifile.setTicksPerQuarterNote(tpq);
        midifile.addTempo(metatrack, 0, tempo);

        Instruments meta = Instruments("metatrack", 0, 0);
        instrument_tracks.push_back(meta);
    }

    MidiConvert::MidiConvert(int tpq, double tempoInit){
        this->tpq = tpq;
        timePos = 0;
        metatrack = 0;
        tempo = tempoInit;
        midifile.addTrack();

        midifile.setTicksPerQuarterNote(tpq);
        midifile.addTempo(metatrack, 0, tempo);

        Instruments meta = Instruments("metatrack", 0, 0);
        instrument_tracks.push_back(meta);
    }

    void MidiConvert::addInstrument(std::string instrument){
        Instruments inst = Instruments(instrument, 90, static_cast<int>(instrument_tracks.size()));
        instrument_tracks.push_back(inst);
    }
    
    void MidiConvert::addInstrument(std::string instrument, int vel){
        Instruments inst = Instruments(instrument, vel, static_cast<int>(instrument_tracks.size()));
        instrument_tracks.push_back(inst);
    }

    void MidiConvert::makeNote(cnv::Note note){
        int end_time = timePos + 4*tpq;
        midifile.addNoteOn(instrument_tracks[1].get_track(), timePos, instrument_tracks[1].get_channel(), note.get_value(), instrument_tracks[1].get_velocity());
        midifile.addNoteOff(instrument_tracks[1].get_track(), end_time, instrument_tracks[1].get_channel(), note.get_value());
    }

    void MidiConvert::makeNote(cnv::Note note, int rhythm){
        int end_time = timePos + 4*tpq;
        int intervals = (end_time - timePos)/rhythm;
        int temp_pos = timePos;

        std::vector<int> interval_positions;

        for(auto _ = 0; temp_pos <= end_time; _++){
            interval_positions.push_back(temp_pos);
            temp_pos += intervals;
        }

        for(auto i = 0; i < static_cast<int>(interval_positions.size()) - 1; i++){
            midifile.addNoteOn(instrument_tracks[1].get_track(), interval_positions[i], instrument_tracks[1].get_channel(), note.get_value(), instrument_tracks[1].get_velocity());
            midifile.addNoteOff(instrument_tracks[1].get_track(), interval_positions[i+1], instrument_tracks[1].get_channel(), note.get_value());
        }

    }

    void MidiConvert::makeChord(cnv::Chord chord){
        int end_time = timePos + 4*tpq;
        
        std::vector<Note> notes = chord.get_notes();
        for(auto it = notes.begin(); it != notes.end(); ++it){
            makeNote(*it);
        }
        this->timePos = end_time;
    }

    void MidiConvert::makeChord(cnv::Chord chord, int rhythm){
        int end_time = timePos + 4*tpq;

        if(rhythm % 2 != 0){
            rhythm += 1;
        }

        std::vector<Note> notes = chord.get_notes();
        for(auto it = notes.begin(); it != notes.end(); ++it){
            makeNote(*it, rhythm);
        }

        this->timePos = end_time;
    }

    bool MidiConvert::makeFile(){
        this->midifile.sortTracks();

        bool success = this->midifile.write("progression.mid");

        return success;
    }
}