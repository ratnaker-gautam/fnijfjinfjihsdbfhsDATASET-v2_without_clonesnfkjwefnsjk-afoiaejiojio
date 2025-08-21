//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_LISTEN_SOCKETS 10

int main(int argc, char *argv[]) {
    int listen_sockets[MAX_LISTEN_SOCKETS];
    struct sockaddr_in server_addr;
    socklen_t client_len = sizeof(struct sockaddr_in);
    int client_fd;

    // Create listen sockets
    for (int i = 0; i < MAX_LISTEN_SOCKETS; i++) {
        listen_sockets[i] = socket(AF_INET, SOCK_STREAM, 0);
        if (listen_sockets[i] < 0) {
            perror("socket creation failed");
            exit(EXIT_FAILURE);
        }
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(80);

    // Bind listen sockets to server address
    for (int i = 0; i < MAX_LISTEN_SOCKETS; i++) {
        if (bind(listen_sockets[i], (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("bind failed");
            exit(EXIT_FAILURE);
        }
    }

    // Listen for incoming connections
    for (int i = 0; i < MAX_LISTEN_SOCKETS; i++) {
        if (listen(listen_sockets[i], 3) < 0) {
            perror("listen failed");
            exit(EXIT_FAILURE);
        }
    }

    // Accept incoming connections
    for (int i = 0; i < MAX_LISTEN_SOCKETS; i++) {
        client_fd = accept(listen_sockets[i], (struct sockaddr *)&server_addr, &client_len);
        if (client_fd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Check if client is trying to connect to port 80
        if (ntohs(server_addr.sin_port) != 80) {
            close(client_fd);
            printf("Connection refused. Client tried to connect to non-HTTP port %d.\n", ntohs(server_addr.sin_port));
        } else {
            // Allow connection to proceed
            printf("Connection accepted. Client IP address: %s, port: %d.\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));
        }
    }

    // Close listen sockets
    for (int i = 0; i < MAX_LISTEN_SOCKETS; i++) {
        close(listen_sockets[i]);
    }

    return 0;
}