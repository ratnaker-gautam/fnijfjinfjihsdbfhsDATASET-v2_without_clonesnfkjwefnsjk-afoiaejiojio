//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_MESSAGE_LENGTH 1024

struct client {
    int sock;
    char name[50];
};

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT)
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sock, MAX_CLIENTS);

    while (1) {
        struct client client;
        int client_sock = accept(sock, (struct sockaddr *)NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("New client connected: %s\n", inet_ntoa(server_addr.sin_addr));

        // Receive name from client
        char buffer[50];
        recv(client_sock, buffer, 50, 0);
        client.name[0] = '\0';
        strcpy(client.name, buffer);

        // Broadcast message to all clients
        char message[1024];
        printf("Client %s: %s\n", client.name, message);
        sendto(sock, message, strlen(message), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

        // Handle client messages
        while (1) {
            char buffer[50];
            recv(client_sock, buffer, 50, 0);
            if (strcmp(buffer, "QUIT") == 0) {
                printf("Client %s quit\n", client.name);
                break;
            }

            char *message = "You said: ";
            strcat(message, buffer);
            sendto(sock, message, strlen(message), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
        }

        close(client_sock);
    }

    return 0;
}