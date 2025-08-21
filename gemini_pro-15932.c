//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

typedef struct client {
    int sockfd;
    struct sockaddr_in addr;
    char name[32];
} client_t;

client_t clients[MAX_CLIENTS];
int num_clients = 0;

int main() {
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    while (1) {
        char msg[MAX_MSG_SIZE];
        int sender_addr_len = sizeof(addr);
        recvfrom(sockfd, msg, MAX_MSG_SIZE, 0, (struct sockaddr *)&addr, &sender_addr_len);

        if (strcmp(msg, "HELLO") == 0) {
            // New client connected
            if (num_clients == MAX_CLIENTS) {
                // Server is full
                sendto(sockfd, "FULL", 4, 0, (struct sockaddr *)&addr, sender_addr_len);
                continue;
            }

            // Add new client to list
            clients[num_clients].sockfd = sockfd;
            clients[num_clients].addr = addr;
            snprintf(clients[num_clients].name, 32, "Client%d", num_clients + 1);
            sendto(sockfd, clients[num_clients].name, strlen(clients[num_clients].name), 0, (struct sockaddr *)&addr, sender_addr_len);
            num_clients++;
        } else if (strcmp(msg, "QUIT") == 0) {
            // Client disconnected
            for (int i = 0; i < num_clients; i++) {
                if (clients[i].sockfd == sockfd) {
                    // Remove client from list
                    for (int j = i; j < num_clients - 1; j++) {
                        clients[j] = clients[j + 1];
                    }
                    num_clients--;
                    break;
                }
            }
        } else {
            // Regular message
            for (int i = 0; i < num_clients; i++) {
                if (clients[i].sockfd != sockfd) {
                    // Send message to all other clients
                    sendto(sockfd, msg, strlen(msg), 0, (struct sockaddr *)&clients[i].addr, sizeof(clients[i].addr));
                }
            }
        }
    }

    close(sockfd);
    return EXIT_SUCCESS;
}