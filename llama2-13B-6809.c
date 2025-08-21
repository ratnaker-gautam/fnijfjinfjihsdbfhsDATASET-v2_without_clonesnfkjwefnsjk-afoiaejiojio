//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 8080

struct user {
    char *name;
    char *message;
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT)
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    listen(sock, 5);

    char buffer[BUFFER_SIZE];

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("Accept failed");
            exit(1);
        }

        printf("Client connected from IP address %s\n", inet_ntoa(client_addr.sin_addr));

        while (1) {
            read(client_sock, buffer, BUFFER_SIZE);
            printf("Received message from client: %s\n", buffer);

            char *message = malloc(BUFFER_SIZE);
            scanf("%s", message);
            printf("Server message: %s\n", message);

            send(client_sock, message, strlen(message), 0);
        }

        close(client_sock);
    }

    return 0;
}