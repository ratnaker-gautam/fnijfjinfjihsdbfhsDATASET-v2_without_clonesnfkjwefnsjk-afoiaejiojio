//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void handle_client(int sock);
void handle_server(int sock);

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sock, 3);

    printf("Listening for connections...\n");

    int client_sock = accept(sock, NULL, NULL);
    handle_client(client_sock);

    close(client_sock);
    close(sock);

    return 0;
}

void handle_client(int sock) {
    char buffer[1024];
    int bytes_read;

    while ((bytes_read = read(sock, buffer, 1024)) > 0) {
        printf("Client message: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, client!";
        send(sock, message, strlen(message), 0);
    }

    if (bytes_read == 0) {
        printf("Client disconnected\n");
    }
}

void handle_server(int sock) {
    char buffer[1024];
    int bytes_read;

    while ((bytes_read = read(sock, buffer, 1024)) > 0) {
        printf("Server message: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, server!";
        send(sock, message, strlen(message), 0);
    }

    if (bytes_read == 0) {
        printf("Client disconnected\n");
    }
}