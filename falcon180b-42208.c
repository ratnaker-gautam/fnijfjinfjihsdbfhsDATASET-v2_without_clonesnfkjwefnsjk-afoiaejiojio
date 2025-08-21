//Falcon-180B DATASET v1.0 Category: Chat server ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define MAX_MESSAGE_LENGTH 100

int main(int argc, char *argv[]) {
    int server_socket, new_socket, client_socket[MAX_CLIENTS], max_clients = 0;
    struct sockaddr_in server_addr, client_addr;
    char message[MAX_MESSAGE_LENGTH];
    char username[20];
    socklen_t addr_size;
    int opt = 1;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        return 1;
    }

    // Set options on socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("Error setting options on socket\n");
        return 1;
    }

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);

    // Bind socket to address and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Error listening on socket\n");
        return 1;
    }

    printf("Server is now listening on port 12345...\n");

    while (1) {
        // Accept a new connection
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size)) < 0) {
            printf("Error accepting new connection\n");
            continue;
        }

        printf("New client connected with IP address %s and port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Find an available slot for the new client
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == 0) {
                client_socket[i] = new_socket;
                max_clients++;
                break;
            }
        }

        if (max_clients == MAX_CLIENTS) {
            send(new_socket, "Server is full. Please try again later.\n", strlen("Server is full. Please try again later."), 0);
            close(new_socket);
            continue;
        }

        // Request username from new client
        send(new_socket, "Enter your username: ", strlen("Enter your username: "), 0);
        memset(username, 0, sizeof(username));
        recv(new_socket, username, sizeof(username), 0);

        // Broadcast new client's username to all connected clients
        for (int i = 0; i < max_clients; i++) {
            if (client_socket[i] > 0) {
                send(client_socket[i], username, strlen(username), 0);
            }
        }
    }

    return 0;
}