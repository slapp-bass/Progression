#include "MidiCovnert.h"

#include "midifile.h"
#include "Chord.h"
#include "Note.h"
#include <vector>
#include "Instruments.h"
#include <string>
#include <iostream>

namespace cnv{
    MidiConvert::MidiConvert(){
        smf::MidiFile midifile;
        tpq = 480;
        timePos = 0;
        metatrack = 0;
        tempo = 120.0;

        midifile.setTicksPerQuarterNote(tpq);
        midifile.addTempo(metatrack, 0, tempo);

        Instruments meta = Instruments("metatrack", 0, 0);
        instrument_tracks.push_back(meta);
    }

    MidiConvert::MidiConvert(int tpq, double tempoInit){
        smf::MidiFile midifile;
        this->tpq = tpq;
        timePos = 0;
        metatrack = 0;
        tempo = tempoInit;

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
        int end_time = timePos+ 4*tpq;
        midifile.addNoteOn(instrument_tracks[1].get_track(), timePos, instrument_tracks[1].get_channel(), note.get_value(), instrument_tracks[1].get_velocity());
        midifile.addNoteOff(instrument_tracks[1].get_track(), end_time, instrument_tracks[1].get_channel(), note.get_value());
    }

    void MidiConvert::makeChord(cnv::Chord chord){
        int end_time = timePos+ 4*tpq;
        
        std::vector<Note> notes = chord.get_notes();
        for(auto it = notes.begin(); it != notes.end(); ++it){
            makeNote(*it);
        }
        this->timePos += end_time;
    }

    bool MidiConvert::makeFile(){
        this->midifile.sortTracks();

        bool success = this->midifile.write("progression.mid");

        return success;
    }
}