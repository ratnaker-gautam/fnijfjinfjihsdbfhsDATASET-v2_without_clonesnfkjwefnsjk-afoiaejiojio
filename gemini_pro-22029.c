//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 9000
#define MAX_PLAYERS 10

typedef struct {
    int sockfd;
    char name[32];
    int score;
} player_t;

player_t players[MAX_PLAYERS];
int num_players = 0;

void *player_thread(void *arg) {
    int sockfd = *(int *)arg;
    char buf[256];

    // Receive the player's name
    recv(sockfd, buf, sizeof(buf), 0);
    strcpy(players[num_players].name, buf);

    // Send the player's score
    sprintf(buf, "%d", players[num_players].score);
    send(sockfd, buf, strlen(buf), 0);

    // Close the socket
    close(sockfd);

    return NULL;
}

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    // Set the socket options
    int optval = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    // Bind the socket to the port
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        return -1;
    }

    // Listen for connections
    listen(sockfd, MAX_PLAYERS);

    // Accept connections
    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            continue;
        }

        // Create a new thread for the player
        pthread_t tid;
        if (pthread_create(&tid, NULL, player_thread, &newsockfd) != 0) {
            perror("pthread_create");
            close(newsockfd);
            continue;
        }

        // Add the player to the list of players
        players[num_players].sockfd = newsockfd;
        num_players++;
    }

    // Close the socket
    close(sockfd);

    return 0;
}