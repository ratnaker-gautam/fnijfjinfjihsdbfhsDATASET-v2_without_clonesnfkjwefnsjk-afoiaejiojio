//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: real-life
/*
 * Example C Chat Server Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char client_ip[INET_ADDRSTRLEN];
    char message[BUF_SIZE];

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // Setup server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        // Accept incoming connection
        if ((client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("accept");
            exit(1);
        }

        // Get client IP address
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
        printf("Client %s connected.\n", client_ip);

        while (1) {
            // Receive message from client
            if (recv(client_sock, message, BUF_SIZE, 0) < 0) {
                perror("recv");
                exit(1);
            }

            // Send message to all clients
            if (send(client_sock, message, BUF_SIZE, 0) < 0) {
                perror("send");
                exit(1);
            }
        }
    }

    close(sock);
    return 0;
}