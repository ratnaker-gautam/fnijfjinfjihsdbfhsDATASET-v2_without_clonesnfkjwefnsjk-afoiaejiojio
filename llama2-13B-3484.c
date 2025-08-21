//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct user {
    char name[50];
    char message[100];
};

int main(int argc, char *argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(struct sockaddr_in);
    char buffer[256];
    struct user client_user;

    // Create the server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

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

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            continue;
        }

        // Read the client's message
        read(client_fd, buffer, 256);
        printf("Client message: %s\n", buffer);

        // Create a new user structure to store the client's information
        memset(&client_user, 0, sizeof(client_user));
        strcpy(client_user.name, "Guest");
        strcpy(client_user.message, buffer);

        // Broadcast the client's message to all connected clients
        sendto(server_fd, buffer, strlen(buffer), 0, (struct sockaddr *)&client, client_len);

        // Wait for a response from another client
        printf("Waiting for a response...\n");
        read(server_fd, buffer, 256);

        // Print the response from another client
        printf("Response from %s: %s\n", client_user.name, buffer);

        // Close the client socket
        close(client_fd);
    }

    return 0;
}