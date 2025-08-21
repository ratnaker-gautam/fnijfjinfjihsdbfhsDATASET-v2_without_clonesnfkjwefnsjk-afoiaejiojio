//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_MESSAGE_LENGTH 256

struct client {
    int sock;
    char name[50];
};

int main() {
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(listen_sock, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", ntohs(server_addr.sin_port));

    while (1) {
        struct client *client = (struct client *)malloc(sizeof(struct client));
        int client_sock = accept(listen_sock, (struct sockaddr *)NULL, NULL);

        printf("New client connected! Name: %s\n", client->name);

        // Handle client messages
        while (1) {
            char message[MAX_MESSAGE_LENGTH];
            int bytes_read = read(client_sock, message, MAX_MESSAGE_LENGTH);

            if (bytes_read <= 0) {
                break;
            }

            printf("Received message from %s: %s\n", client->name, message);

            // Broadcast message to all clients
            char broadcast_message[MAX_MESSAGE_LENGTH];
            sprintf(broadcast_message, "From %s: %s", client->name, message);
            send(listen_sock, broadcast_message, strlen(broadcast_message), 0);
        }

        free(client);
    }

    close(listen_sock);
    return 0;
}