//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[1024];

    // Create a listening socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read the binary data from the client
        read(client_sock, buffer, 1024);

        // Convert the binary data to the correct endianness
        if (strcmp(argv[1], "big-endian") == 0) {
            // Big-endian conversion
            char *ptr = buffer;
            for (int i = 0; i < 1024; i++) {
                buffer[i] = (ptr[i] << 8) | (ptr[i + 1] >> 8);
            }
        } else if (strcmp(argv[1], "little-endian") == 0) {
            // Little-endian conversion
            char *ptr = buffer;
            for (int i = 0; i < 1024; i++) {
                buffer[i] = (ptr[i] << 8) | (ptr[i + 1] << 0);
            }
        } else {
            printf("Invalid endianness specified. Exiting...\n");
            exit(EXIT_FAILURE);
        }

        // Send the converted binary data back to the client
        send(client_sock, buffer, 1024, 0);

        // Close the socket
        close(client_sock);
    }

    return 0;
}