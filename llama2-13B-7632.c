//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 100
#define MAX_PACKET_SIZE 1024

struct client_info {
    int sock;
    char ip[INET_ADDRSTRLEN];
    char port[6];
};

void handle_client(int sock) {
    char buffer[MAX_PACKET_SIZE];
    int recv_len = recv(sock, buffer, MAX_PACKET_SIZE, 0);
    if (recv_len > 0) {
        printf("Client: %s\n", buffer);
        // Process client request
    } else {
        close(sock);
    }
}

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, MAX_CLIENT_CONNECTIONS);

    while (1) {
        struct client_info client;
        int client_sock = accept(sock, (struct sockaddr *)&client.ip, (socklen_t*)&client.port);
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }

        printf("New client connection from %s:%s\n", client.ip, client.port);

        // Handle client connection
        handle_client(client_sock);

        close(client_sock);
    }

    close(sock);
    return 0;
}