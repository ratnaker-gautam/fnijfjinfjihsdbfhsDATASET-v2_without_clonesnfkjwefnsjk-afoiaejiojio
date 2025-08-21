//LLAMA2-13B DATASET v1.0 Category: Memory Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8888

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];
    int correct = 0;

    // Create the server socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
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
        if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Greet the client
        printf("Client connected from %s\n", inet_ntoa(client.sin_addr));

        // Game loop
        while (1) {
            // Send a memory card to the client
            sprintf(buffer, "%d", correct);
            send(client_sock, buffer, strlen(buffer), 0);

            // Receive the client's response
            recv(client_sock, buffer, 256, 0);

            // Check if the client's response is correct
            if (strcmp(buffer, "CORRECT") == 0) {
                correct++;
                printf("Correct! The answer is %d\n", correct);
            } else {
                printf("Incorrect. The answer is %d\n", correct);
            }

            // Send the next memory card
            sprintf(buffer, "%d", correct + 1);
            send(client_sock, buffer, strlen(buffer), 0);
        }

        // Close the client socket
        close(client_sock);
    }

    // Close the server socket
    close(sock);

    return 0;
}