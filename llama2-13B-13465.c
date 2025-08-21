//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <net/if.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 100
#define MAX_MESSAGE_LENGTH 1024

struct client_info {
    int sock;
    char name[50];
};

int main(void) {
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in listen_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    bind(listen_sock, (struct sockaddr *)&listen_addr, sizeof(listen_addr));
    listen(listen_sock, 3);

    while (1) {
        struct client_info client;
        socklen_t client_len = sizeof(client);
        int client_sock = accept(listen_sock, (struct sockaddr *)&client, &client_len);

        // Print client name and connection message
        char message[MAX_MESSAGE_LENGTH];
        recv(client_sock, message, MAX_MESSAGE_LENGTH, 0);
        printf("Client %s connected\n", client.name);

        // Handle client messages
        while (1) {
            char command[MAX_MESSAGE_LENGTH];
            recv(client_sock, command, MAX_MESSAGE_LENGTH, 0);

            if (strcmp(command, " Print") == 0) {
                char message[MAX_MESSAGE_LENGTH];
                recv(client_sock, message, MAX_MESSAGE_LENGTH, 0);
                printf("Client %s: %s\n", client.name, message);
            } else if (strcmp(command, "Quit") == 0) {
                break;
            }
        }

        close(client_sock);
    }

    return 0;
}