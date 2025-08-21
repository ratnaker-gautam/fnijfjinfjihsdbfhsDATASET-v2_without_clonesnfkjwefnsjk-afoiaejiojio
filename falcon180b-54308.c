//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

// Struct to hold client socket information
typedef struct {
    int sock;
    struct sockaddr_in addr;
} client_t;

int main(int argc, char *argv[]) {
    int server_sock, new_sock, max_sock, client_sock[MAX_CLIENTS], valread, sd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind server address
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_sock, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port 8080\n");

    while (1) {
        // Accept a new connection
        if ((new_sock = accept(server_sock, (struct sockaddr *)&client_addr, sizeof(client_addr))) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Find an available socket for the new client
        for (sd = 0; sd < MAX_CLIENTS; sd++) {
            if (client_sock[sd] == 0) {
                client_sock[sd] = new_sock;
                break;
            }
        }

        // If no available socket was found, close the new connection
        if (sd == MAX_CLIENTS) {
            close(new_sock);
            printf("No available sockets\n");
            continue;
        }

        // Add the new client to the list of active clients
        printf("New client connected\n");
        fflush(stdout);
    }

    return 0;
}