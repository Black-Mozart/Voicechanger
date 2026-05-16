#ifndef PRESETS_H
#define PRESETS_H

/*
 * Apply a simple preset effect to an audio buffer
 * buffer: pointer to float audio samples
 * frames: number of samples in the buffer
 * preset: name of the preset ("anime", "vader", etc.)
 */
void apply_preset(float* buffer, unsigned long frames, const char* preset);

#endif
