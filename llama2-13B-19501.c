//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for connections on port %d...\n", PORT);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr*) &client_addr, &client_len);

        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }

        char buffer[1024];
        int bytes_read = read(client_sock, buffer, 1024);

        if (bytes_read < 0) {
            perror("Read failed");
            close(client_sock);
            continue;
        }

        printf("Received message: %s\n", buffer);

        char message[1024];
        printf("Please enter a message: ");
        fgets(message, 1024, stdin);

        if (strlen(message) > 0) {
            send(client_sock, message, strlen(message), 0);
        }

        close(client_sock);
    }

    close(sock);
    return 0;
}