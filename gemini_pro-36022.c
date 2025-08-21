//GEMINI-pro DATASET v1.0 Category: Encryption ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_PLAYERS 4
#define MAX_MESSAGE_LENGTH 256

struct player {
    int socket;
    char name[32];
    int key;
};

struct game {
    struct player players[MAX_PLAYERS];
    int num_players;
    int current_player;
    char message[MAX_MESSAGE_LENGTH];
};

void encrypt_message(char *message, int key) {
    for (int i = 0; i < strlen(message); i++) {
        message[i] = (message[i] + key) % 256;
    }
}

void decrypt_message(char *message, int key) {
    for (int i = 0; i < strlen(message); i++) {
        message[i] = (message[i] - key + 256) % 256;
    }
}

void send_message(struct game *game, char *message) {
    for (int i = 0; i < game->num_players; i++) {
        encrypt_message(message, game->players[i].key);
        send(game->players[i].socket, message, strlen(message), 0);
    }
}

void receive_message(struct game *game, int player_index) {
    char message[MAX_MESSAGE_LENGTH];
    recv(game->players[player_index].socket, message, MAX_MESSAGE_LENGTH, 0);
    decrypt_message(message, game->players[player_index].key);
    strcpy(game->message, message);
}

int main() {
    struct sockaddr_in server_addr;
    int server_socket, client_socket;
    socklen_t client_addr_len;
    struct sockaddr_in client_addr;

    // Create the server socket.
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the server address.
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind the server socket to the address.
    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections.
    if (listen(server_socket, MAX_PLAYERS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Create the game.
    struct game game;
    game.num_players = 0;
    game.current_player = 0;

    // Main game loop.
    while (1) {
        // Accept incoming connections.
        client_addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &client_addr_len);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Add the new player to the game.
        game.players[game.num_players].socket = client_socket;
        strcpy(game.players[game.num_players].name, "Player");
        game.players[game.num_players].key = rand() % 256;
        game.num_players++;

        // Send a welcome message to the new player.
        char message[MAX_MESSAGE_LENGTH];
        sprintf(message, "Welcome to the game, %s!", game.players[game.num_players - 1].name);
        send_message(&game, message);

        // Start the game.
        while (1) {
            // Get the current player's message.
            receive_message(&game, game.current_player);

            // Send the message to all the other players.
            send_message(&game, game.message);

            // Update the current player.
            game.current_player = (game.current_player + 1) % game.num_players;
        }
    }

    // Close the server socket.
    close(server_socket);

    return EXIT_SUCCESS;
}