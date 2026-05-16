#include "audio.h"
#include "net.h"
#include "presets.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <portaudio.h>

#define SERVER_HOST "127.0.0.1"
#define SERVER_PORT 50007

/*
 * Print all available PortAudio devices with their input/output channels.
 * Useful for selecting the correct mic and output device.
 */
void list_devices() {
    PaError err = Pa_Initialize();
    if(err != paNoError) {
        printf("Error initializing PortAudio for device listing: %s\n", Pa_GetErrorText(err));
        return;
    }

    int numDevices = Pa_GetDeviceCount();
    const PaDeviceInfo* info;
    printf("\nAvailable audio devices:\n");
    for(int i = 0; i < numDevices; i++) {
        info = Pa_GetDeviceInfo(i);
        printf("%d: %s (Inputs: %d, Outputs: %d)\n",
               i, info->name, info->maxInputChannels, info->maxOutputChannels);
    }
    printf("\nUse the --device \"Device Name\" argument to select output.\n\n");

    Pa_Terminate();
}

/*
 * Main program:
 *  - Initializes audio
 *  - Connects to Python server
 *  - Starts real-time streaming
 *  - Supports presets, WAV output, optional device selection
 */
int main(int argc, char** argv) {
    char* preset      = "anime"; // default preset
    char* out_wav     = NULL;    // optional WAV output file
    char* device_name = NULL;    // optional output device (VB-Cable, etc.)

    // Parse command line arguments
    for(int i = 1; i < argc; i++) {
        if(strcmp(argv[i], "--preset") == 0 && i+1 < argc)       preset      = argv[++i];
        else if(strcmp(argv[i], "--wav") == 0 && i+1 < argc)     out_wav     = argv[++i];
        else if(strcmp(argv[i], "--device") == 0 && i+1 < argc)  device_name = argv[++i];
    }

    // List all devices so user can pick the right mic/output
    list_devices();

    // FIX: Connect to Python server BEFORE starting audio stream.
    // Previously connect_server() was never called, so sockfd stayed -1
    // and all send/receive calls silently failed.
    printf("Connecting to Python server at %s:%d...\n", SERVER_HOST, SERVER_PORT);
    if(connect_server(SERVER_HOST, SERVER_PORT) != 0) {
        printf("Failed to connect to Python server. Make sure server.py is running.\n");
        return -1;
    }
    printf("Connected to Python server.\n");

    // Initialize PortAudio (input/output audio)
    if(init_audio(device_name) != 0) {
        printf("Failed to initialize audio\n");
        close_server();
        return -1;
    }

    // Start the main audio stream loop
    start_stream(preset, out_wav);

    // Cleanup
    close_server();
    cleanup_audio();

    printf("VoiceChanger exited successfully.\n");
    return 0;
}
