//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define MAX_MESSAGE_LENGTH 256

struct client_info {
    int sock;
    char name[50];
};

int main(int argc, char *argv[]) {
    int listen_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char message[MAX_MESSAGE_LENGTH];
    int i, j;

    // Create the listen socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the listen socket to the address and port
    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 5) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    // Loop indefinitely to handle incoming connections
    while (1) {
        // Accept an incoming connection
        client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept failed");
            exit(1);
        }

        // Get the client's name
        printf("New client connected: %s\n", inet_ntoa(client_addr.sin_addr));
        scanf("%49s", message);

        // Handle the client's message
        if (strcmp(message, "Hello") == 0) {
            printf("Hello, %s!\n", message);
        } else if (strcmp(message, "Goodbye") == 0) {
            printf("Goodbye, %s!\n", message);
        } else {
            printf("Invalid message\n");
        }

        // Close the client socket
        close(client_fd);
    }

    return 0;
}