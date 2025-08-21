//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 3);

    printf("Listening on port %d...\n", PORT);

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    int bytes_read = recv(client_sock, buffer, BUFFER_SIZE, 0);
    if (bytes_read < 0) {
        perror("Recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Received message: %s\n", buffer);

    char *message = "Hello, client!";
    int bytes_sent = send(client_sock, message, strlen(message), 0);
    if (bytes_sent < 0) {
        perror("Send failed");
        exit(EXIT_FAILURE);
    }

    printf("Sent message: %s\n", message);

    close(client_sock);
    close(sock);

    return 0;
}