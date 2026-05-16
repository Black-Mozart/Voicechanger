#ifndef NET_H
#define NET_H

int connect_server(const char* host, int port);
void close_server();
void send_audio(float* buffer, unsigned long frames);
void receive_audio(float* buffer, unsigned long frames);

#endif
