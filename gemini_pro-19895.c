//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_BUFFER_SIZE 1024

// Player struct
typedef struct {
    int socket;
    char name[32];
    int x;
    int y;
} Player;

// Game state struct
typedef struct {
    Player players[MAX_CLIENTS];
    int num_players;
} GameState;

// Function to initialize the game state
void init_game_state(GameState *game_state) {
    game_state->num_players = 0;
    for (int i = 0; i < MAX_CLIENTS; i++) {
        game_state->players[i].socket = -1;
        strcpy(game_state->players[i].name, "");
        game_state->players[i].x = 0;
        game_state->players[i].y = 0;
    }
}

// Function to handle a new client connection
void handle_new_client(GameState *game_state, int client_socket) {
    // Get the client's name
    char buffer[MAX_BUFFER_SIZE];
    recv(client_socket, buffer, MAX_BUFFER_SIZE, 0);
    strcpy(game_state->players[game_state->num_players].name, buffer);

    // Add the client to the game state
    game_state->players[game_state->num_players].socket = client_socket;
    game_state->num_players++;
}

// Function to handle a client's movement
void handle_client_movement(GameState *game_state, int client_socket, char *buffer) {
    // Get the player's new position
    int x, y;
    sscanf(buffer, "%d %d", &x, &y);

    // Update the player's position in the game state
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (game_state->players[i].socket == client_socket) {
            game_state->players[i].x = x;
            game_state->players[i].y = y;
        }
    }
}

// Function to send the game state to all clients
void send_game_state(GameState *game_state) {
    // Serialize the game state into a buffer
    char buffer[MAX_BUFFER_SIZE];
    int buffer_size = 0;
    for (int i = 0; i < game_state->num_players; i++) {
        buffer_size += sprintf(buffer + buffer_size, "%s %d %d\n", game_state->players[i].name, game_state->players[i].x, game_state->players[i].y);
    }

    // Send the buffer to all clients
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (game_state->players[i].socket != -1) {
            send(game_state->players[i].socket, buffer, buffer_size, 0);
        }
    }
}

int main() {
    // Initialize the game state
    GameState game_state;
    init_game_state(&game_state);

    // Create a socket for listening for new client connections
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket to reuse the address and port
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    // Bind the socket to the specified port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for new client connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Main game loop
    while (1) {
        // Accept new client connections
        fd_set read_fds;
        FD_ZERO(&read_fds);
        FD_SET(server_socket, &read_fds);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (game_state.players[i].socket != -1) {
                FD_SET(game_state.players[i].socket, &read_fds);
            }
        }
        int max_fd = server_socket;
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (game_state.players[i].socket != -1) {
                max_fd = fmax(max_fd, game_state.players[i].socket);
            }
        }
        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            perror("select");
            return EXIT_FAILURE;
        }

        // Handle new client connections
        if (FD_ISSET(server_socket, &read_fds)) {
            int client_socket = accept(server_socket, NULL, NULL);
            if (client_socket == -1) {
                perror("accept");
                return EXIT_FAILURE;
            }
            handle_new_client(&game_state, client_socket);
        }

        // Handle client movement
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (game_state.players[i].socket != -1 && FD_ISSET(game_state.players[i].socket, &read_fds)) {
                char buffer[MAX_BUFFER_SIZE];
                recv(game_state.players[i].socket, buffer, MAX_BUFFER_SIZE, 0);
                handle_client_movement(&game_state, game_state.players[i].socket, buffer);
            }
        }

        // Send the game state to all clients
        send_game_state(&game_state);
    }

    // Close the server socket
    close(server_socket);

    return EXIT_SUCCESS;
}