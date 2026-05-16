# VoiceChanger

A **real-time voice changer** built with **C (PortAudio)** and **Python**, connected over a local TCP socket. Your microphone input is streamed to a Python server for DSP/AI processing, then played back in real time through your speakers or a virtual mic (VB-Cable / VoiceMeeter).

Works on **Windows** and **Linux**.

---

## Features

- Real-time mic → speaker pipeline via PortAudio
- TCP socket bridge between C client and Python processing server
- Built-in presets: `anime`, `vader`, `madara`, `deep`, `clean`
- Optional WAV recording of the processed output
- Virtual mic output support (VB-Cable, VoiceMeeter)
- Python server is ready to plug in AI voice models or advanced DSP

---

## Project Structure

```
voicechanger/
├── c_client/
│   ├── main.c          # Entry point — arg parsing, connects to server, starts stream
│   ├── audio.c         # PortAudio init, stream loop, callback
│   ├── net.c           # TCP socket: connect, send_audio, receive_audio
│   ├── presets.c       # Local DSP presets (gain-based placeholder)
│   ├── dsp.c           # Reserved for future DSP expansion
│   ├── utils.c         # WAV file recording helpers
│   ├── CMakeLists.txt
│   └── include/
│       ├── audio.h
│       ├── net.h
│       ├── presets.h
│       ├── dsp.h
│       └── utils.h
└── python_server/
    ├── server.py       # TCP server — receives audio, applies preset, sends back
    ├── voice_ai.py     # DSP/AI processing logic (extend this)
    └── requirements.txt
```

---

## Prerequisites

### C Client

| Requirement | Windows | Linux |
|-------------|---------|-------|
| PortAudio | [portaudio.com/download.html](http://www.portaudio.com/download.html) | `sudo apt install portaudio19-dev` |
| CMake ≥ 3.10 | [cmake.org](https://cmake.org/download/) | `sudo apt install cmake` |
| Compiler | Visual Studio or MinGW | `sudo apt install build-essential` |

### Python Server

- Python ≥ 3.8
- Install dependencies:

```bash
pip install -r python_server/requirements.txt
```

---

## Build (C Client)

```bash
cd c_client
mkdir build && cd build
cmake ..
cmake --build .
```

On Linux this produces `./voicechanger`. On Windows (MinGW) it produces `voicechanger.exe`.

---

## Usage

> **Important:** Start the Python server first, then run the C client.

### Step 1 — Start the Python server

```bash
# Default preset (anime)
python python_server/server.py

# Choose a specific preset
python python_server/server.py vader
python python_server/server.py deep
```

### Step 2 — Run the C client

```bash
./voicechanger [options]
```

#### Options

| Flag | Description | Default |
|------|-------------|---------|
| `--preset <name>` | Effect preset to apply locally | `anime` |
| `--wav <file.wav>` | Record processed output to a WAV file | *(disabled)* |
| `--device <name>` | Output device name (e.g. VB-Cable) | system default |

#### Examples

```bash
# Run with defaults (anime preset, no recording)
./voicechanger

# Darth Vader preset, record to file
./voicechanger --preset vader --wav output.wav

# Route output to VB-Cable virtual mic
./voicechanger --preset anime --device "CABLE Input (VB-Audio Virtual Cable)"
```

When started, the client prints all available audio devices — copy the exact device name for use with `--device`.

---

## Presets

| Preset | Effect |
|--------|--------|
| `anime` | Brightened / energetic voice |
| `vader` | Deep, low voice |
| `madara` | Slightly deep |
| `deep` | General deep voice |
| `clean` | No effect (passthrough) |

> Current presets use a simple gain multiplier as a placeholder. Replace the logic in `voice_ai.py` (Python) or `presets.c` (C) with real pitch shifting, formant shifting, or an AI voice model.

---

## Adding AI Voice Processing

Edit `python_server/voice_ai.py`. The `apply_preset` function receives a NumPy `float32` array and must return one of the same length:

```python
import numpy as np

def apply_preset(frame: np.ndarray, preset: str = 'clean') -> np.ndarray:
    if preset == 'anime':
        # TODO: replace with real pitch shift / AI model
        return frame * 1.2
    elif preset == 'vader':
        return frame * 0.7
    # add your model here
    return frame
```

Possible integrations:
- **RVC / so-vits-svc** for AI voice cloning
- **librosa** for pitch/tempo shifting
- **pyworld** for vocoder-based voice effects

---

## Virtual Mic Setup (Windows)

To use VoiceChanger as a mic input in Discord, OBS, etc.:

1. Install [VB-Cable](https://vb-audio.com/Cable/) (free)
2. Run: `./voicechanger --device "CABLE Input (VB-Audio Virtual Cable)"`
3. In Discord/OBS set your microphone to **VB-Audio Virtual Cable**

---

## Troubleshooting

**`Failed to connect to Python server`**  
→ Make sure `server.py` is running before starting the C client.

**No audio / silent output**  
→ Run without arguments first — the device list prints at startup. Use `--device` with the exact device name shown.

**WAV file is empty**  
→ Pass `--wav output.wav` and let the stream run for a few seconds before Ctrl+C.

**High latency**  
→ Lower `FRAMES_PER_BUFFER` in `audio.c` (default: 1024). Try 256 or 512 — lower values reduce latency but increase CPU load.

**Windows: linker errors with sockets**  
→ `ws2_32.lib` is linked automatically via `#pragma comment` in `net.c`. Ensure you are using MinGW or MSVC.

---

## License

MIT
