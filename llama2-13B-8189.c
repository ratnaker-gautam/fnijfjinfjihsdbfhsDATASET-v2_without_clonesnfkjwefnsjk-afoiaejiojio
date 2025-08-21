//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PLAYERS 10
#define MAX_GUESSES 10

struct player {
    char name[50];
    int score;
};

struct game {
    int num_players;
    struct player players[MAX_PLAYERS];
    int current_player;
    int game_state;
};

int main() {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    struct game game;

    // Initialize game
    game.num_players = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        game.players[i].score = 0;
        game.players[i].name[0] = '\0';
    }
    game.current_player = 0;
    game.game_state = 0;

    // Start server
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    while (1) {
        // Accept client connection
        if ((client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Handle client connection
        while (1) {
            // Send game state to client
            if (send(client_sock, &game.game_state, sizeof(game.game_state), 0) < 0) {
                perror("send failed");
                exit(EXIT_FAILURE);
            }

            // Receive client guess from client
            char guess;
            if (recv(client_sock, &guess, 1, 0) < 0) {
                perror("recv failed");
                exit(EXIT_FAILURE);
            }

            // Update game state and score
            game.game_state = game.game_state * 2 + guess;
            for (int i = 0; i < MAX_PLAYERS; i++) {
                if (game.players[i].name[0] != '\0') {
                    if (guess == game.players[i].name[0]) {
                        game.players[i].score++;
                    }
                }
            }

            // Send updated game state to client
            if (send(client_sock, &game.game_state, sizeof(game.game_state), 0) < 0) {
                perror("send failed");
                exit(EXIT_FAILURE);
            }

            // Check for game over
            if (game.game_state == 0) {
                break;
            }
        }

        // Close client connection
        close(client_sock);
    }

    close(sock);

    return 0;
}