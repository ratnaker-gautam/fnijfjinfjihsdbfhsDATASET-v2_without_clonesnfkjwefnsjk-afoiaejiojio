//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define MAX_MESSAGE_LENGTH 1024

struct client {
    int sock;
    char name[50];
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind server address to socket
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept incoming connections
    struct client *client = NULL;
    while (1) {
        // Accept connection
        if ((client = (struct client *)malloc(sizeof(struct client))) == NULL) {
            perror("malloc failed");
            exit(EXIT_FAILURE);
        }

        if (accept(sock, (struct sockaddr *)NULL, NULL) < 0) {
            perror("accept failed");
            free(client);
            continue;
        }

        // Print connection information
        printf("Connection accepted from client %s...\n", client->name);

        // Read and write messages
        while (1) {
            char message[MAX_MESSAGE_LENGTH];
            int message_len = recv(client->sock, message, MAX_MESSAGE_LENGTH, 0);
            if (message_len < 0) {
                perror("recv failed");
                break;
            }

            printf("Received message from client %s: %s\n", client->name, message);

            // Send response message
            char *response = "Hello, client!";
            send(client->sock, response, strlen(response), 0);
        }

        // Close connection
        close(client->sock);
        free(client);
    }

    return 0;
}