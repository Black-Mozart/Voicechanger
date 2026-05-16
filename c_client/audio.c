#include "audio.h"
#include "presets.h"
#include "net.h"
#include "utils.h"
#include <portaudio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SAMPLE_RATE      48000
#define FRAMES_PER_BUFFER 1024

static PaStream* stream = NULL;

// This callback is called by PortAudio whenever a buffer of audio is ready
static int pa_callback(const void* input, void* output,
        unsigned long frameCount,
        const PaStreamCallbackTimeInfo* timeInfo,
        PaStreamCallbackFlags statusFlags,
        void* userData) {

    float* in  = (float*)input;
    float* out = (float*)output;

    float buffer[FRAMES_PER_BUFFER];

    // Copy input from mic
    memcpy(buffer, in, frameCount * sizeof(float));

    // Send audio to Python server for processing
    send_audio(buffer, frameCount);

    // Receive processed audio from Python server
    receive_audio(buffer, frameCount);

    // Apply local DSP preset as fallback / extra effect
    apply_preset(buffer, frameCount, (const char*)userData);

    // Copy to output (speaker or virtual mic)
    memcpy(out, buffer, frameCount * sizeof(float));

    // Write to WAV if recording is enabled
    write_wav_buffer(buffer, frameCount);

    return paContinue;
}

// Initialize PortAudio system
int init_audio(const char* device_name) {
    PaError err = Pa_Initialize();
    if(err != paNoError) return -1;

    // TODO: implement proper device selection using Pa_OpenStream with
    // a device index from Pa_GetDeviceCount / Pa_GetDeviceInfo.
    select_output_device(device_name);
    return 0;
}

// Cleanup PortAudio resources
void cleanup_audio() {
    Pa_Terminate();
}

// Start main stream loop
void start_stream(const char* preset, const char* out_wav) {
    // FIX: open the WAV file BEFORE the stream starts so write_wav_buffer
    // has a valid file handle. Previously finalize_wav tried to open the
    // file at the end, after all data had already been "written" (lost).
    open_wav_file(out_wav);

    Pa_OpenDefaultStream(&stream,
                         1,               // input channels
                         1,               // output channels
                         paFloat32,
                         SAMPLE_RATE,
                         FRAMES_PER_BUFFER,
                         pa_callback,
                         (void*)preset);  // pass preset to callback

    Pa_StartStream(stream);

    printf("Streaming... Press Ctrl+C to stop.\n");
    while(Pa_IsStreamActive(stream)) Pa_Sleep(100);

    Pa_StopStream(stream);
    Pa_CloseStream(stream);

    // Patch and close WAV file with correct header
    finalize_wav(out_wav);
}
