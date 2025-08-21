//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    int bytes_read = recv(sock, buffer, BUFFER_SIZE, 0);
    if (bytes_read < 0) {
        perror("Recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Received message: %s\n", buffer);

    char message[] = "Hello, server!";
    send(sock, message, strlen(message), 0);

    char buffer2[BUFFER_SIZE];
    bytes_read = recv(sock, buffer2, BUFFER_SIZE, 0);
    if (bytes_read < 0) {
        perror("Recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Received message 2: %s\n", buffer2);

    close(sock);
    return 0;
}