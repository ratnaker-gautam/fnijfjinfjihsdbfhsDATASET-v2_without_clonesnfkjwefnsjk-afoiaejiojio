//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, cli_sock;
    struct sockaddr_in server, client;
    socklen_t clilen;
    char buffer[BUFFER_SIZE];
    char *message;
    int running = 1;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (running) {
        // Accept an incoming connection
        clilen = sizeof(client);
        cli_sock = accept(sock, (struct sockaddr *)&client, &clilen);
        if (cli_sock < 0) {
            perror("Accept failed");
            exit(1);
        }

        // Read data from the client
        read(cli_sock, buffer, BUFFER_SIZE);
        message = buffer;

        // Handle the message
        if (strcmp(message, "QUIT") == 0) {
            running = 0;
        } else {
            // Send the message back to the client
            send(cli_sock, message, strlen(message), 0);
        }

        // Close the client socket
        close(cli_sock);
    }

    // Close the server socket
    close(sock);

    return 0;
}