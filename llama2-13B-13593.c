//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <net/if.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_MESSAGE_LEN 1024

struct client_data {
    int sock;
    char message[MAX_MESSAGE_LEN];
};

void *client_handler(void *data) {
    struct client_data *client = data;
    char buffer[MAX_MESSAGE_LEN];
    int bytes_read;

    while (1) {
        bytes_read = recv(client->sock, buffer, MAX_MESSAGE_LEN, 0);
        if (bytes_read <= 0) {
            break;
        }
        printf("Client: %s\n", buffer);

        // Compute and send the next number
        int num = client->message[0] - '0';
        char message[MAX_MESSAGE_LEN];
        sprintf(message, "%d", num);
        send(client->sock, message, strlen(message), 0);
    }

    return NULL;
}

int main() {
    int sock;
    struct client_data clients[MAX_CLIENTS];

    // Create sockets
    for (int i = 0; i < MAX_CLIENTS; i++) {
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket");
            exit(1);
        }
        clients[i].sock = sock;
    }

    // Start client handlers
    for (int i = 0; i < MAX_CLIENTS; i++) {
        pthread_t thread;
        client_handler(clients + i);
    }

    // Wait for all clients to finish
    for (int i = 0; i < MAX_CLIENTS; i++) {
        pthread_join(clients[i].sock, NULL);
    }

    return 0;
}