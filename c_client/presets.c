#include "presets.h"
#include <string.h>

/*
 * Apply a simple preset effect
 * Currently just multiplies audio by a constant
 * Replace with DSP or AI for real effects later
 */
void apply_preset(float* buffer, unsigned long frames, const char* preset){
    if(strcmp(preset,"anime")==0){
        for(unsigned long i=0; i<frames; i++)
            buffer[i] *= 1.2f;   // bright/energetic
    }
    else if(strcmp(preset,"vader")==0){
        for(unsigned long i=0; i<frames; i++)
            buffer[i] *= 0.7f;   // deep/Darth Vader
    }
    else if(strcmp(preset,"madara")==0){
        for(unsigned long i=0; i<frames; i++)
            buffer[i] *= 0.9f;   // slightly deep
    }
    else if(strcmp(preset,"deep")==0){
        for(unsigned long i=0; i<frames; i++)
            buffer[i] *= 0.8f;   // general deep
    }
    else {
        // clean/no effect
    }
}
