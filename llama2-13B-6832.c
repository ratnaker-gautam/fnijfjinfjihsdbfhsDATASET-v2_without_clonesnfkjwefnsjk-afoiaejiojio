//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_MESSAGE_LEN 512

struct client {
    int sock;
    char name[MAX_CLIENT_LEN];
};

int main(int argc, char *argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(struct sockaddr_in);
    char buffer[MAX_MESSAGE_LEN];

    // Create the server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // Bind the server socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", server.sin_port);

    while (1) {
        // Accept an incoming connection
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            continue;
        }

        // Get the client name
        printf("New client connected: %s\n", inet_ntoa(client.sin_addr));

        // Read and write messages to the client
        while (1) {
            read(client_fd, buffer, MAX_MESSAGE_LEN);
            if (buffer[0] == '\0') {
                break;
            }

            printf("Received message from client: %s\n", buffer);

            // Send a response back to the client
            char *message = "Hello, client!";
            send(client_fd, message, strlen(message), 0);
        }

        // Close the client socket
        close(client_fd);
    }

    return 0;
}