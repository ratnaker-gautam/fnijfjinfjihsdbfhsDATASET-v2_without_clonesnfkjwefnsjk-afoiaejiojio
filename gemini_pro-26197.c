//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define PORT 5000
#define MAX_CLIENTS 10

struct client_info {
    int sockfd;
    char username[256];
};

struct client_info clients[MAX_CLIENTS];

int main() {
    int sockfd, newsockfd, n, i;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind");
        return 1;
    }

    listen(sockfd, MAX_CLIENTS);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd == -1) {
            perror("accept");
            continue;
        }

        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd == 0) {
                clients[i].sockfd = newsockfd;
                strcpy(clients[i].username, "Unknown");
                break;
            }
        }

        if (i == MAX_CLIENTS) {
            printf("Server is full.\n");
            close(newsockfd);
            continue;
        }

        printf("New client connected: %s\n", inet_ntoa(cli_addr.sin_addr));

        char buffer[256];
        n = recv(newsockfd, buffer, sizeof(buffer), 0);
        if (n == -1) {
            perror("recv");
            close(newsockfd);
            continue;
        }

        if (strncmp(buffer, "USERNAME", strlen("USERNAME")) == 0) {
            strcpy(clients[i].username, buffer + strlen("USERNAME "));
            printf("Client %s has set their username to %s\n", inet_ntoa(cli_addr.sin_addr), clients[i].username);
        } else {
            printf("Client %s has sent a message: %s\n", inet_ntoa(cli_addr.sin_addr), buffer);
        }

        char message[256];
        sprintf(message, "Welcome to the chat server, %s!", clients[i].username);
        n = send(newsockfd, message, strlen(message), 0);
        if (n == -1) {
            perror("send");
            close(newsockfd);
            continue;
        }

        while (1) {
            n = recv(newsockfd, buffer, sizeof(buffer), 0);
            if (n == -1) {
                perror("recv");
                close(newsockfd);
                break;
            } else if (n == 0) {
                printf("Client %s has disconnected\n", inet_ntoa(cli_addr.sin_addr));
                close(newsockfd);
                break;
            }

            printf("Client %s has sent a message: %s\n", inet_ntoa(cli_addr.sin_addr), buffer);
            for (i = 0; i < MAX_CLIENTS; i++) {
                if (clients[i].sockfd != newsockfd && clients[i].sockfd != 0) {
                    n = send(clients[i].sockfd, buffer, strlen(buffer), 0);
                    if (n == -1) {
                        perror("send");
                        close(newsockfd);
                        break;
                    }
                }
            }
        }
    }

    close(sockfd);
    return 0;
}