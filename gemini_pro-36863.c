//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>

// Shared data
int game_running = 1;
char map[10][10];
int player_positions[4][2];

// Player structs
typedef struct {
    int id;
    char name[20];
    int position[2];
} Player;

// Thread function
void *player_thread(void *arg) {
    Player *player = (Player *)arg;

    // Player loop
    while (game_running) {
        // Get input
        char input[100];
        printf("(%s) Enter a command: ", player->name);
        fgets(input, 100, stdin);

        // Parse input
        char command[20];
        char arg1[20];
        sscanf(input, "%s %s", command, arg1);

        // Execute command
        if (strcmp(command, "move") == 0) {
            // Check if the move is valid
            int new_x = player->position[0];
            int new_y = player->position[1];
            if (strcmp(arg1, "north") == 0) {
                new_y--;
            } else if (strcmp(arg1, "south") == 0) {
                new_y++;
            } else if (strcmp(arg1, "east") == 0) {
                new_x++;
            } else if (strcmp(arg1, "west") == 0) {
                new_x--;
            }
            if (new_x >= 0 && new_x < 10 && new_y >= 0 && new_y < 10 && map[new_y][new_x] == ' ') {
                // Move the player
                player->position[0] = new_x;
                player->position[1] = new_y;
                printf("(%s) Moved to %d, %d\n", player->name, player->position[0], player->position[1]);
            } else {
                printf("(%s) Invalid move\n", player->name);
            }
        } else if (strcmp(command, "exit") == 0) {
            // Exit the game
            game_running = 0;
            printf("(%s) Exiting the game\n", player->name);
        } else {
            // Unknown command
            printf("(%s) Unknown command\n", player->name);
        }
    }

    return NULL;
}

int main() {
    // Create the map
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            map[i][j] = ' ';
        }
    }

    // Create the players
    Player players[4];
    for (int i = 0; i < 4; i++) {
        players[i].id = i;
        sprintf(players[i].name, "Player %d", i);
        players[i].position[0] = i;
        players[i].position[1] = i;
    }

    // Create the threads
    pthread_t threads[4];
    for (int i = 0; i < 4; i++) {
        pthread_create(&threads[i], NULL, player_thread, &players[i]);
    }

    // Wait for the threads to finish
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}