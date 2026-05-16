import socket
import sys
import numpy as np
from voice_ai import apply_preset

HOST       = '127.0.0.1'
PORT       = 50007
FRAME_SIZE = 1024

# FIX: accept preset from command-line instead of hardcoding "anime"
preset = sys.argv[1] if len(sys.argv) > 1 else 'anime'
print(f"Using preset: {preset}")

def recv_all(sock, count):
    """Ensure we receive exactly 'count' bytes before returning."""
    buf = b''
    while len(buf) < count:
        more = sock.recv(count - len(buf))
        if not more:
            return None
        buf += more
    return buf

# Start Python server
s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
s.bind((HOST, PORT))
s.listen(1)
print(f"Server listening on {HOST}:{PORT}")

conn, addr = s.accept()
print(f"Connected: {addr}")

while True:
    # Receive audio frame (float32 = 4 bytes per sample)
    data = recv_all(conn, FRAME_SIZE * 4)
    if not data:
        break
    frame = np.frombuffer(data, dtype=np.float32).copy()

    # Apply DSP/AI processing
    frame = apply_preset(frame, preset)

    # Send processed audio back to C client
    conn.send(frame.astype(np.float32).tobytes())

conn.close()
s.close()
print("Server closed.")
