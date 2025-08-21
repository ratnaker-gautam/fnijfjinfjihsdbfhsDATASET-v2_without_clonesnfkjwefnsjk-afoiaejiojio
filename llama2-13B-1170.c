//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 100
#define MAX_MESSAGE_LENGTH 1024

struct client_info {
    int sock;
    char IP[INET_ADDRSTRLEN];
};

int main(void) {
    int listen_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_MESSAGE_LENGTH];
    struct client_info clients[MAX_CLIENT_CONNECTIONS];
    int i, j;

    // Create a listening socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);

    // Bind the listening socket to the address and port
    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 5) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept failed");
            exit(1);
        }

        // Store the client address and socket in the client_info array
        for (i = 0; i < MAX_CLIENT_CONNECTIONS; i++) {
            if (clients[i].sock == 0) {
                clients[i].sock = client_fd;
                inet_pton(AF_INET, &client_addr.sin_addr, clients[i].IP);
                break;
            }
        }

        // Handle incoming messages from clients
        while (1) {
            read(client_fd, buffer, MAX_MESSAGE_LENGTH);
            if (buffer[0] == '\0') {
                break;
            }

            // Send the message to all other clients
            for (j = 0; j < MAX_CLIENT_CONNECTIONS; j++) {
                if (clients[j].sock != client_fd) {
                    send(clients[j].sock, buffer, strlen(buffer), 0);
                }
            }
        }

        // Close the client socket
        close(client_fd);
    }

    return 0;
}