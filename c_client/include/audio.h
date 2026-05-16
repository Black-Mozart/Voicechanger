#ifndef AUDIO_H
#define AUDIO_H

/*
 * Initialize audio system
 * device_name: optional, allows selecting specific output (VB-Cable/VoiceMeeter)
 * Returns 0 on success
 */
int init_audio(const char* device_name);

/*
 * Cleanup audio system
 */
void cleanup_audio();

/*
 * Start the main audio stream
 * preset: which effect preset to apply
 * out_wav: optional WAV file to record output
 */
void start_stream(const char* preset, const char* out_wav);

#endif
