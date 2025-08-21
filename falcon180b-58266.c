//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <sys/resource.h>

#define TRUE    1
#define FALSE   0
#define OK      0
#define ERROR  -1
#define PACKET_SIZE 1024

// Global variables
int g_socket = 0;
int g_port = 0;
int g_connected = FALSE;
int g_received = FALSE;
char g_buffer[PACKET_SIZE];

void surreal_init() {
    g_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (g_socket == 0) {
        printf("Error: surreal_init() failed to create socket\n");
        exit(ERROR);
    }
}

void surreal_connect(int port) {
    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);
    if (connect(g_socket, (struct sockaddr *)&server, sizeof(server)) < 0) {
        printf("Error: surreal_connect() failed to connect\n");
        exit(ERROR);
    }
    g_port = port;
    g_connected = TRUE;
}

void surreal_send(char* message) {
    if (g_connected == FALSE) {
        printf("Error: surreal_send() failed to send message, not connected\n");
        exit(ERROR);
    }
    send(g_socket, message, strlen(message), 0);
}

void surreal_receive() {
    char buffer[PACKET_SIZE];
    memset(buffer, 0, PACKET_SIZE);
    recv(g_socket, buffer, PACKET_SIZE, 0);
    printf("Received: %s\n", buffer);
    g_received = TRUE;
}

void surreal_close() {
    close(g_socket);
    g_socket = 0;
    g_connected = FALSE;
    g_received = FALSE;
}

int surreal_run() {
    surreal_init();
    surreal_connect(8080);
    surreal_send("Hello, surreal world!");
    surreal_receive();
    surreal_close();
    return OK;
}

int main() {
    surreal_run();
    return 0;
}