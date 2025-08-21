//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: curious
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

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create the server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept an incoming connection
    client_fd = accept(server_fd, (struct sockaddr *)&client, &client_len);
    if (client_fd < 0) {
        perror("Accept failed");
        exit(1);
    }

    // Greet the client
    printf("Welcome, %s! You are connected to the curious chat server...\n",
           inet_ntoa(client.sin_addr));

    while (1) {
        // Read message from client
        read(client_fd, buffer, 255);

        // Handle the message
        if (strcmp(buffer, "QUIT") == 0) {
            printf("Goodbye, %s! You have disconnected from the curious chat server...\n",
                   inet_ntoa(client.sin_addr));
            close(client_fd);
            break;
        } else {
            printf("You say: %s\n", buffer);
        }

        // Send the message back to the client
        send(client_fd, buffer, strlen(buffer), 0);
    }

    close(client_fd);
    close(server_fd);

    return 0;
}