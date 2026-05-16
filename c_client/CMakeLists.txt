cmake_minimum_required(VERSION 3.10)
project(VoiceChanger C)

set(CMAKE_C_STANDARD 11)

# --- Include directories ---
# include your local headers
include_directories(include)

# Include system PortAudio headers
include_directories(/usr/include)

# --- Build executable ---
add_executable(voicechanger
    main.c
    audio.c
    dsp.c
    presets.c
    net.c
    utils.c
)

# --- Link libraries ---
# Link PortAudio and pthread (pthread needed on Linux)
target_link_libraries(voicechanger portaudio pthread)
