#ifndef UTILS_H
#define UTILS_H

/* Select output device (note: currently advisory only — see utils.c) */
void select_output_device(const char* device_name);

/*
 * Open WAV file for recording. Call BEFORE start_stream().
 * Writes a placeholder WAV header that is fixed up by finalize_wav().
 */
void open_wav_file(const char* filename);

/* Write float32 samples to the open WAV file */
void write_wav_buffer(float* buffer, unsigned long frames);

/*
 * Patch the WAV header with the real data size and close the file.
 * Call AFTER the audio stream stops.
 */
void finalize_wav(const char* filename);

#endif
