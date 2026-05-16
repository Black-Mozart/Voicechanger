#include "net.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

static int sockfd = -1;

// Connect to Python server
int connect_server(const char* host, int port) {
#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);
#endif
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0) return -1;

    struct sockaddr_in server;
    server.sin_family      = AF_INET;
    server.sin_port        = htons(port);
    server.sin_addr.s_addr = inet_addr(host);

    if(connect(sockfd, (struct sockaddr*)&server, sizeof(server)) < 0) return -1;
    return 0;
}

// Close server connection
void close_server() {
#ifdef _WIN32
    closesocket(sockfd);
    WSACleanup();
#else
    close(sockfd);
#endif
    sockfd = -1;
}

// Send audio buffer to Python server
void send_audio(float* buffer, unsigned long frames) {
    if(sockfd < 0) return;
    int total = frames * sizeof(float);
    int sent  = 0;
    char* ptr = (char*)buffer;
    // FIX: Loop until all bytes are sent (send() may send fewer than requested)
    while(sent < total) {
        int n = send(sockfd, ptr + sent, total - sent, 0);
        if(n <= 0) return;
        sent += n;
    }
}

// Receive processed audio buffer from Python server
void receive_audio(float* buffer, unsigned long frames) {
    if(sockfd < 0) return;
    int total    = frames * sizeof(float);
    int received = 0;
    char* ptr    = (char*)buffer;
    // FIX: Loop until all bytes are received (recv() may return partial data)
    while(received < total) {
        int n = recv(sockfd, ptr + received, total - received, 0);
        if(n <= 0) return;
        received += n;
    }
}
