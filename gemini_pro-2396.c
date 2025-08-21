//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_PLAYERS 2

// Player structure
typedef struct {
    int id;
    char name[32];
    int score;
} Player;

// Game state
struct {
    Player players[MAX_PLAYERS];
    int num_players;
    int current_player;
} game;

// Function to send a message to all players
void broadcast(char *message) {
    for (int i = 0; i < game.num_players; i++) {
        send(game.players[i].id, message, strlen(message), 0);
    }
}

// Function to handle a new player connection
void handle_new_player(int sockfd) {
    // Receive player name
    char name[32];
    recv(sockfd, name, sizeof(name), 0);

    // Add player to game state
    game.players[game.num_players].id = sockfd;
    game.players[game.num_players].score = 0;
    strcpy(game.players[game.num_players].name, name);
    game.num_players++;

    // Send welcome message to player
    char welcome[64];
    sprintf(welcome, "Welcome to the game, %s!", name);
    send(sockfd, welcome, strlen(welcome), 0);

    // Broadcast new player's name to all players
    char message[64];
    sprintf(message, "%s has joined the game!", name);
    broadcast(message);
}

// Function to handle a player's turn
void handle_player_turn(int sockfd) {
    // Receive player's guess
    char guess[32];
    recv(sockfd, guess, sizeof(guess), 0);

    // Check if guess is correct
    char correct_guess[] = "Correct!";
    char incorrect_guess[] = "Incorrect!";
    if (strcmp(guess, "secret") == 0) {
        // Send correct guess message to player
        send(sockfd, correct_guess, strlen(correct_guess), 0);

        // Update player's score
        game.players[game.current_player].score++;

        // Broadcast player's score to all players
        char message[64];
        sprintf(message, "%s has guessed correctly and now has a score of %d!", game.players[game.current_player].name, game.players[game.current_player].score);
        broadcast(message);
    } else {
        // Send incorrect guess message to player
        send(sockfd, incorrect_guess, strlen(incorrect_guess), 0);
    }

    // End player's turn
    game.current_player = (game.current_player + 1) % game.num_players;
}

// Main function
int main() {
    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Bind socket to port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return 1;
    }

    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return 1;
    }

    // Initialize game state
    game.num_players = 0;
    game.current_player = 0;

    // Main loop
    while (1) {
        // Accept new connections
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd == -1) {
            perror("accept");
            continue;
        }

        // Handle new player connection
        handle_new_player(client_sockfd);

        // Handle player's turn
        handle_player_turn(client_sockfd);
    }

    // Close socket
    close(sockfd);

    return 0;
}