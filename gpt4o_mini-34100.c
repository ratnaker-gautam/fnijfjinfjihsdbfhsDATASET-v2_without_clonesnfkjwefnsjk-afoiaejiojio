//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>

#define SERVER_PORT 12345
#define BUFFER_SIZE 2048
#define GAIN_FACTOR 2

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void process_audio_data(short *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        data[i] = (short)(data[i] * GAIN_FACTOR);
    }
}

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        handle_error("Socket creation failed");
    }

    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(SERVER_PORT);

    // Bind the socket
    if (bind(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        handle_error("Binding failed");
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        handle_error("Listening failed");
    }
    printf("Server listening on port %d...\n", SERVER_PORT);

    while (1) {
        // Accept incoming connection
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            handle_error("Accepting connection failed");
        }
        printf("Client connected.\n");

        // Receive audio data
        short buffer[BUFFER_SIZE];
        ssize_t bytes_received = recv(client_sock, buffer, sizeof(buffer), 0);
        if (bytes_received < 0) {
            handle_error("Receiving audio data failed");
        }

        // Process audio data
        process_audio_data(buffer, bytes_received / sizeof(short));

        // Send processed audio data back to client
        ssize_t bytes_sent = send(client_sock, buffer, bytes_received, 0);
        if (bytes_sent < 0) {
            handle_error("Sending processed audio data failed");
        }

        printf("Processed and sent audio data back to client.\n");
        close(client_sock);
    }

    close(sock);
    return 0;
}