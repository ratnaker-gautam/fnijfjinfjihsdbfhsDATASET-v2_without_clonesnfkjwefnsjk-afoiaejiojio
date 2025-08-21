//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 5
#define MAX_PACKET_SIZE 1024

struct client_info {
    int sock;
    char ip_addr[INET_ADDRSTRLEN];
    char username[256];
};

int main(int argc, char *argv[]) {
    int listen_sock, client_sock;
    struct sockaddr_in listen_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_PACKET_SIZE];
    struct client_info clients[MAX_CLIENT_CONNECTIONS];
    int i, j;

    // Create the listen socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("Error creating listen socket");
        exit(1);
    }

    // Set up the listen address
    memset(&listen_addr, 0, sizeof(listen_addr));
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &listen_addr.sin_addr);

    // Bind the listen socket to the address and port
    if (bind(listen_sock, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
        perror("Error binding listen socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_sock, 3) < 0) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        // Accept an incoming connection
        client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("Error accepting incoming connection");
            exit(1);
        }

        // Print the client's IP address and port
        printf("New client connection from IP address %s and port %d\n",
            inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Add the client to the list of connected clients
        for (i = 0; i < MAX_CLIENT_CONNECTIONS; i++) {
            if (strcmp(clients[i].username, "") == 0) {
                strcpy(clients[i].username, "Guest");
                break;
            }
        }
        clients[i].sock = client_sock;

        // Handle incoming data from the client
        while (1) {
            // Receive data from the client
            recv(client_sock, buffer, MAX_PACKET_SIZE, 0);

            // Check if the client sent a command
            if (strcmp(buffer, "QUIT") == 0) {
                // Close the client connection
                close(client_sock);
                break;
            }

            // Check if the client sent a request to list all connected clients
            else if (strcmp(buffer, "LIST") == 0) {
                // Send the list of connected clients to the client
                for (j = 0; j < MAX_CLIENT_CONNECTIONS; j++) {
                    if (clients[j].sock != -1) {
                        send(client_sock, clients[j].username, strlen(clients[j].username), 0);
                    }
                }
            }

            // Check if the client sent a request to disconnect a client
            else if (strcmp(buffer, "DISCONNECT") == 0) {
                // Find the client to disconnect
                for (j = 0; j < MAX_CLIENT_CONNECTIONS; j++) {
                    if (strcmp(clients[j].username, clients[i].username) == 0) {
                        // Close the client connection
                        close(clients[j].sock);
                        break;
                    }
                }
            }
        }
    }

    // Close the listen socket
    close(listen_sock);

    return 0;
}