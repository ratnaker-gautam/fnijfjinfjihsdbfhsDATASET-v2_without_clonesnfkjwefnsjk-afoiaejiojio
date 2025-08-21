//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_PLAYERS 10
#define MAX_MESSAGE_SIZE 256
#define PORT 5000

typedef struct player {
    int sockfd;
    char name[16];
    int score;
} player;

player players[MAX_PLAYERS];
int num_players;

void *handle_client(void *arg) {
    int sockfd = *(int *)arg;
    char buffer[MAX_MESSAGE_SIZE];
    int recv_size;

    while ((recv_size = recv(sockfd, buffer, MAX_MESSAGE_SIZE, 0)) > 0) {
        if (strncmp(buffer, "JOIN", 4) == 0) {
            // Player is joining the game
            char name[16];
            sscanf(buffer, "JOIN %s", name);
            strcpy(players[num_players].name, name);
            players[num_players].sockfd = sockfd;
            num_players++;
        } else if (strncmp(buffer, "MESSAGE", 7) == 0) {
            // Player is sending a message
            char message[MAX_MESSAGE_SIZE];
            sscanf(buffer, "MESSAGE %s", message);
            for (int i = 0; i < num_players; i++) {
                if (players[i].sockfd != sockfd) {
                    send(players[i].sockfd, message, strlen(message) + 1, 0);
                }
            }
        } else if (strncmp(buffer, "SCORE", 5) == 0) {
            // Player is submitting their score
            int score;
            sscanf(buffer, "SCORE %d", &score);
            players[sockfd].score = score;
        }
    }

    // Player has left the game
    for (int i = 0; i < num_players; i++) {
        if (players[i].sockfd == sockfd) {
            num_players--;
            for (int j = i; j < num_players; j++) {
                players[j] = players[j + 1];
            }
            break;
        }
    }

    close(sockfd);
    pthread_exit(NULL);
}

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    pthread_t tid;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            continue;
        }

        // Create a new thread to handle the client
        if (pthread_create(&tid, NULL, handle_client, &newsockfd) < 0) {
            perror("Error creating thread");
            continue;
        }
    }

    return 0;
}