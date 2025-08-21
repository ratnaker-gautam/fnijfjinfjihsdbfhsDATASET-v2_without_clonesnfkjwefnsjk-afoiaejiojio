//Code Llama-13B DATASET v1.0 Category: Network Topology Mapper ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

void handle_client(int client_sock);

int main(int argc, char *argv[]) {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    char client_ip[INET_ADDRSTRLEN];
    char buffer[BUF_SIZE];

    // Create socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Bind socket to address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    // Accept incoming connections
    client_addr_len = sizeof(client_addr);
    client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }

    // Get client IP address
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
    printf("Client connected: %s\n", client_ip);

    // Handle client connection
    handle_client(client_sock);

    // Close socket
    close(server_sock);

    return 0;
}

void handle_client(int client_sock) {
    char buffer[BUF_SIZE];
    int n;

    // Receive data from client
    n = recv(client_sock, buffer, BUF_SIZE, 0);
    if (n < 0) {
        perror("recv failed");
        exit(1);
    }

    printf("Received %d bytes from client\n", n);

    // Send data to client
    n = send(client_sock, buffer, n, 0);
    if (n < 0) {
        perror("send failed");
        exit(1);
    }

    printf("Sent %d bytes to client\n", n);

    // Close client connection
    close(client_sock);
}