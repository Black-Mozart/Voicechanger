#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define SAMPLE_RATE   48000
#define NUM_CHANNELS  1
#define BITS_PER_SAMPLE 32   // float32

static FILE*    wav_file         = NULL;
static uint32_t wav_data_bytes   = 0;

// -------------------------------------------------------------------------
// WAV header helpers
// -------------------------------------------------------------------------

// Write a 4-byte little-endian uint32 to file
static void write_u32(FILE* f, uint32_t v) {
    fputc(v & 0xFF, f);
    fputc((v >> 8)  & 0xFF, f);
    fputc((v >> 16) & 0xFF, f);
    fputc((v >> 24) & 0xFF, f);
}

// Write a 2-byte little-endian uint16 to file
static void write_u16(FILE* f, uint16_t v) {
    fputc(v & 0xFF, f);
    fputc((v >> 8) & 0xFF, f);
}

/*
 * Write a standard 44-byte WAV header.
 * data_bytes: size of the PCM data section (0 = placeholder at start).
 */
static void write_wav_header(FILE* f, uint32_t data_bytes) {
    uint32_t byte_rate   = SAMPLE_RATE * NUM_CHANNELS * (BITS_PER_SAMPLE / 8);
    uint16_t block_align = NUM_CHANNELS * (BITS_PER_SAMPLE / 8);

    fwrite("RIFF", 1, 4, f);
    write_u32(f, 36 + data_bytes);   // overall file size - 8
    fwrite("WAVE", 1, 4, f);

    // fmt chunk
    fwrite("fmt ", 1, 4, f);
    write_u32(f, 16);                // fmt chunk size
    write_u16(f, 3);                 // audio format: 3 = IEEE float
    write_u16(f, NUM_CHANNELS);
    write_u32(f, SAMPLE_RATE);
    write_u32(f, byte_rate);
    write_u16(f, block_align);
    write_u16(f, BITS_PER_SAMPLE);

    // data chunk
    fwrite("data", 1, 4, f);
    write_u32(f, data_bytes);        // will be patched in finalize_wav
}

// -------------------------------------------------------------------------
// Public API
// -------------------------------------------------------------------------

/*
 * Open WAV file for recording and write a placeholder header.
 * Call this BEFORE starting the audio stream.
 */
void open_wav_file(const char* filename) {
    if(!filename) return;
    wav_file       = fopen(filename, "wb");
    wav_data_bytes = 0;
    if(!wav_file) {
        printf("Warning: could not open WAV file: %s\n", filename);
        return;
    }
    // Write a placeholder header; will be fixed with real size in finalize_wav
    write_wav_header(wav_file, 0);
}

// Choose output device (VB-Cable, etc.)
// FIX: was a no-op stub; still a stub, but documented honestly.
// Full implementation requires using Pa_OpenStream with a specific device index.
void select_output_device(const char* device_name) {
    if(device_name)
        printf("Note: --device '%s' noted. Full device selection requires Pa_OpenStream "
               "with a device index (see audio.c TODO).\n", device_name);
}

// Write float32 PCM samples to the WAV file
void write_wav_buffer(float* buffer, unsigned long frames) {
    if(!wav_file) return;
    fwrite(buffer, sizeof(float), frames, wav_file);
    wav_data_bytes += frames * sizeof(float);
}

/*
 * Seek back to the WAV header and patch in the real data size, then close.
 * Previously this tried to OPEN the file here (after all writing was done),
 * which meant no data was ever written.
 */
void finalize_wav(const char* filename) {
    if(!wav_file || !filename) return;
    // Patch RIFF chunk size (offset 4) and data chunk size (offset 40)
    fseek(wav_file, 4,  SEEK_SET); write_u32(wav_file, 36 + wav_data_bytes);
    fseek(wav_file, 40, SEEK_SET); write_u32(wav_file, wav_data_bytes);
    fclose(wav_file);
    wav_file = NULL;
    printf("WAV saved: %s (%u bytes of audio)\n", filename, wav_data_bytes);
}
