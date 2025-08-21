//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 4242

struct user {
    char name[50];
    char message[100];
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        struct user client;
        int client_sock = accept(sock, (struct sockaddr *)NULL, NULL);
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }

        printf("New client connected! Name: %s\n", client.name);

        // Read message from client
        read(client_sock, &client.message, 100);

        // Send message to all connected clients
        sendto(sock, client.message, strlen(client.message), 0,
                 (struct sockaddr *)&server_addr, sizeof(server_addr));

        // Print message from client
        printf("Client %s said: %s\n", client.name, client.message);

        // Close client socket
        close(client_sock);
    }

    return 0;
}