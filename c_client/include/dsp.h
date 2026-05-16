#ifndef DSP_H
#define DSP_H

/*
 * Apply audio preset to a buffer of float samples
 * buffer: array of audio samples
 * frames: number of samples
 * preset: "anime", "vader", "madara", "deep", "clean"
 */
void apply_preset(float* buffer, unsigned long frames, const char* preset);

#endif
