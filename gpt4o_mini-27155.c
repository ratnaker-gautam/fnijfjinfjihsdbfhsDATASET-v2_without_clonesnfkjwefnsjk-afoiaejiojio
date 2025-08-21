//GPT-4o-mini DATASET v1.0 Category: Audio processing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sndfile.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define SAMPLE_RATE 44100
#define MAX_SAMPLES 44100 // 1 second of audio data

void process_audio(short *samples, size_t num_samples) {
    // Simple audio processing: double the amplitude
    for (size_t i = 0; i < num_samples; i++) {
        samples[i] = samples[i] * 2; // Increase amplitude
        // Clamp to avoid overflow
        if (samples[i] > 32767) samples[i] = 32767;
        if (samples[i] < -32768) samples[i] = -32768;
    }
}

void handle_client(int client_socket) {
    short buffer[MAX_SAMPLES];
    sf_count_t num_read;
    
    // Receive audio data from the client
    num_read = recv(client_socket, buffer, sizeof(buffer), 0) / sizeof(short);
    if (num_read < 0) {
        perror("recv");
        close(client_socket);
        return;
    }
    
    // Process the audio data
    process_audio(buffer, num_read);

    // Send processed audio data back to the client
    send(client_socket, buffer, num_read * sizeof(short), 0);
    
    close(client_socket);
}

int start_server() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
    
    if (listen(server_socket, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    
    printf("Server is listening on port %d\n", PORT);
    
    while (1) {
        socklen_t addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("accept");
            continue;
        }
        
        printf("Client connected.\n");
        handle_client(client_socket);
    }
    
    close(server_socket);
    return 0;
}

int main() {
    start_server();
    return 0;
}