//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: single-threaded
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 5

typedef struct {
    int sockfd;
    char username[100];
} client_t;

client_t clients[MAX_CLIENTS];
int num_clients = 0;

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        return 1;
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return 1;
    }

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            return 1;
        }

        if (num_clients >= MAX_CLIENTS) {
            close(newsockfd);
            continue;
        }

        clients[num_clients].sockfd = newsockfd;
        memset(clients[num_clients].username, 0, 100);
        num_clients++;

        printf("New client connected: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Send welcome message
        memset(buffer, 0, 1024);
        strcpy(buffer, "Welcome to the chat server!\n");
        send(newsockfd, buffer, strlen(buffer), 0);

        // Receive username
        memset(buffer, 0, 1024);
        recv(newsockfd, buffer, 1023, 0);
        strcpy(clients[num_clients - 1].username, buffer);

        // Send username confirmation
        memset(buffer, 0, 1024);
        strcpy(buffer, "Your username is: ");
        strcat(buffer, clients[num_clients - 1].username);
        strcat(buffer, "\n");
        send(newsockfd, buffer, strlen(buffer), 0);

        // Join chat
        memset(buffer, 0, 1024);
        strcpy(buffer, clients[num_clients - 1].username);
        strcat(buffer, " has joined the chat.\n");
        for (int i = 0; i < num_clients; i++) {
            if (i != num_clients - 1) {
                send(clients[i].sockfd, buffer, strlen(buffer), 0);
            }
        }

        // Main chat loop
        while (1) {
            memset(buffer, 0, 1024);
            recv(newsockfd, buffer, 1023, 0);

            if (strcmp(buffer, "exit") == 0) {
                break;
            }

            memset(buffer, 0, 1024);
            strcpy(buffer, clients[num_clients - 1].username);
            strcat(buffer, ": ");
            strcat(buffer, buffer);
            strcat(buffer, "\n");

            for (int i = 0; i < num_clients; i++) {
                if (i != num_clients - 1) {
                    send(clients[i].sockfd, buffer, strlen(buffer), 0);
                }
            }
        }

        // Leave chat
        memset(buffer, 0, 1024);
        strcpy(buffer, clients[num_clients - 1].username);
        strcat(buffer, " has left the chat.\n");
        for (int i = 0; i < num_clients; i++) {
            if (i != num_clients - 1) {
                send(clients[i].sockfd, buffer, strlen(buffer), 0);
            }
        }

        close(newsockfd);
        num_clients--;
    }

    close(sockfd);

    return 0;
}