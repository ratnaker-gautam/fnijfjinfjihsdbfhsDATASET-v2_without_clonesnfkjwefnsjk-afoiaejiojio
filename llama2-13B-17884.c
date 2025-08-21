//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

struct server_info {
    int sock;
    struct sockaddr_in server_addr;
};

struct client_info {
    int sock;
    struct sockaddr_in client_addr;
};

void create_server_socket(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }
}

void handle_client_connection(int sock) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }
    printf("New client connection from IP address %s and port %d\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
    // Handle client connection here
}

void handle_client_data(int sock) {
    char buffer[BUFFER_SIZE];
    int bytes_read = recv(sock, buffer, BUFFER_SIZE, 0);
    if (bytes_read < 0) {
        perror("recv failed");
        exit(1);
    }
    printf("Client sent: %s\n", buffer);
    // Handle client data here
}

int main(void) {
    create_server_socket();
    while (1) {
        handle_client_connection(0);
    }
    return 0;
}