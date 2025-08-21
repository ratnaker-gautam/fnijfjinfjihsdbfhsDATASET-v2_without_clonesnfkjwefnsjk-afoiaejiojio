//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define MAX_MESSAGE_LENGTH 1024

struct client_connection {
    int sock;
    char *message;
    size_t message_len;
};

int main(int argc, char *argv[]) {
    int sock_fd, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_MESSAGE_LENGTH];
    struct client_connection clients[MAX_CLIENT_CONNECTIONS];
    int num_clients = 0;

    // Create the server socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the server socket to the address and port
    if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock_fd, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    while (1) {
        // Accept an incoming connection
        client_sock = accept(sock_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        // Add the client to the list of connected clients
        clients[num_clients].sock = client_sock;
        clients[num_clients].message = malloc(MAX_MESSAGE_LENGTH);
        clients[num_clients].message_len = 0;
        num_clients++;

        // Handle incoming messages from clients
        while (1) {
            int bytes_read = read(client_sock, buffer, MAX_MESSAGE_LENGTH);
            if (bytes_read < 0) {
                perror("read failed");
                exit(1);
            }

            // Check if the client has disconnected
            if (bytes_read == 0) {
                break;
            }

            // Handle the incoming message
            clients[num_clients - 1].message_len += bytes_read;
            clients[num_clients - 1].message = realloc(clients[num_clients - 1].message, clients[num_clients - 1].message_len + bytes_read);
            memcpy(clients[num_clients - 1].message + clients[num_clients - 1].message_len - bytes_read, buffer, bytes_read);

            // Send the message to all other clients
            for (int i = 0; i < num_clients; i++) {
                if (i != num_clients - 1) {
                    send(clients[i].sock, clients[num_clients - 1].message, clients[num_clients - 1].message_len, 0);
                }
            }
        }

        // Close the client socket and free the message buffer
        close(clients[num_clients - 1].sock);
        free(clients[num_clients - 1].message);

        // Decrease the number of connected clients
        num_clients--;
    }

    return 0;
}