//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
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

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }

    printf("Connection accepted from client...\n");

    char buffer[1024];
    int bytes_read = read(client_sock, buffer, 1024);
    if (bytes_read < 0) {
        perror("read failed");
        exit(1);
    }

    printf("Received message from client: %s\n", buffer);

    // Recursive function to handle client message
    handle_client(client_sock, buffer);

    close(client_sock);

    return 0;
}

void handle_client(int sock, char *buffer) {
    // Recursive function to handle client message
    if (strcmp(buffer, "Hello") == 0) {
        // Handle "Hello" message
        printf("Hello, client!\n");
        handle_client(sock, "Hello, server!");
    } else if (strcmp(buffer, "Goodbye") == 0) {
        // Handle "Goodbye" message
        printf("Goodbye, client!\n");
        close(sock);
    } else {
        // Handle other messages
        printf("Unknown message: %s\n", buffer);
    }
}