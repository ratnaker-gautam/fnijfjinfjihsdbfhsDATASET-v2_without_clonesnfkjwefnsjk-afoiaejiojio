//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

typedef struct {
    char name[32];
    int score;
} player_t;

typedef struct {
    int num_players;
    player_t players[4];
} game_state_t;

int main() {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    int i, j;
    char buffer[256];
    game_state_t game_state;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Set up the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Initialize the game state
    game_state.num_players = 0;
    for (i = 0; i < 4; i++) {
        strcpy(game_state.players[i].name, "");
        game_state.players[i].score = 0;
    }

    // Main game loop
    while (1) {
        // Accept incoming connections
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            continue;
        }

        // Read the player's name from the client
        memset(buffer, 0, sizeof(buffer));
        read(newsockfd, buffer, sizeof(buffer));
        strcpy(game_state.players[game_state.num_players].name, buffer);

        // Add the player to the game state
        game_state.num_players++;

        // Send the game state to the client
        memset(buffer, 0, sizeof(buffer));
        memcpy(buffer, &game_state, sizeof(game_state));
        write(newsockfd, buffer, sizeof(buffer));

        // Close the connection
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}