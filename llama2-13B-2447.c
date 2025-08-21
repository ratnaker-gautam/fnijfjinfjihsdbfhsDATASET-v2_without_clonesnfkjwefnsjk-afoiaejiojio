//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define BUFFER_SIZE 1024

struct client_info {
    int sock;
    char ip_addr[INET_ADDRSTRLEN];
};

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
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, MAX_CLIENT_CONNECTIONS);

    while (1) {
        struct client_info client;
        socklen_t client_len = sizeof(client);
        if (accept(sock, (struct sockaddr *)&client, &client_len) < 0) {
            perror("Accept failed");
            continue;
        }

        printf("New client connection from IP address: %s\n", client.ip_addr);

        char buffer[BUFFER_SIZE];
        read(client.sock, buffer, BUFFER_SIZE);
        printf("Client message: %s\n", buffer);

        char *message = "Hello, client!";
        send(client.sock, message, strlen(message), 0);

        close(client.sock);
    }

    close(sock);
    return 0;
}