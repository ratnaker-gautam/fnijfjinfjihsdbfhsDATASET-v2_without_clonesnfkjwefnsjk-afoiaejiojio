//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/types.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    char buffer[BUFFER_SIZE];
    int bytes_sent, bytes_received;
    int compression_ratio = 2; // Compression ratio of 2:1

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server socket
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to a specific address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        client_sock = accept(sock, (struct sockaddr *)&client, NULL);
        if (client_sock < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Read data from the client
        bytes_received = read(client_sock, buffer, BUFFER_SIZE);
        if (bytes_received < 0) {
            perror("Read failed");
            exit(EXIT_FAILURE);
        }

        // Compress the data using a custom algorithm
        // (This is where you would implement your own compression algorithm)
        // For this example, we'll just use a simple run-length encoding
        // compression algorithm
        int i, j, k, run_length;
        char *p, *q;

        // Find the longest run of consecutive duplicates in the data
        for (i = 0; i < bytes_received; i++) {
            if (buffer[i] == buffer[i + 1]) {
                run_length = 2;
                for (j = i + 1; j < bytes_received; j++) {
                    if (buffer[j] == buffer[i]) {
                        run_length++;
                    } else {
                        break;
                    }
                }
                // Compress the run of duplicates into a single byte
                buffer[i] = (char)run_length;
                i += run_length - 1;
                break;
            }
        }

        // Send the compressed data back to the client
        bytes_sent = send(client_sock, buffer, i, 0);
        if (bytes_sent < 0) {
            perror("Send failed");
            exit(EXIT_FAILURE);
        }

        // Close the client socket
        close(client_sock);
    }

    close(sock);
    return 0;
}