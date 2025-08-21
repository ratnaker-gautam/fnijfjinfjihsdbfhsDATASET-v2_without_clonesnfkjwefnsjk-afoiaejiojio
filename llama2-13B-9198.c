//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 2048

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 5);

    printf("Server listening on port %d...\n", server_addr.sin_port);

    char buffer[MAX_CLIENT_LENGTH];
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Client connected...\n");

    // Handle client messages
    while (1) {
        recv(client_sock, buffer, MAX_CLIENT_LENGTH, 0);
        printf("Received message from client: %s\n", buffer);

        // Process the message and send a response
        char *message = "Hello, intelligent client!";
        send(client_sock, message, strlen(message), 0);

        // Sleep for a bit before sending the next response
        usleep(100000);
    }

    close(client_sock);
    close(sock);

    return 0;
}