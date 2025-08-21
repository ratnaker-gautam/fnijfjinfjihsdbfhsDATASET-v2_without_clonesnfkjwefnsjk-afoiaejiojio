//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAZE_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    int id;
    Position position;
} Player;

char maze[MAZE_SIZE][MAZE_SIZE];
Player players[MAX_PLAYERS];
pthread_mutex_t maze_mutex;
pthread_cond_t player_moved_condition;

void generate_maze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            maze[i][j] = '#';
        }
    }

    for (int i = 1; i < MAZE_SIZE - 1; i += 2) {
        for (int j = 1; j < MAZE_SIZE - 1; j += 2) {
            maze[i][j] = ' ';
        }
    }

    for (int i = 0; i < MAZE_SIZE; i++) {
        maze[i][0] = ' ';
        maze[i][MAZE_SIZE - 1] = ' ';
    }

    for (int j = 0; j < MAZE_SIZE; j++) {
        maze[0][j] = ' ';
        maze[MAZE_SIZE - 1][j] = ' ';
    }
}

void print_maze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void* player_thread(void* arg) {
    Player* player = (Player*)arg;

    while (true) {
        pthread_mutex_lock(&maze_mutex);

        // Check if the player has reached the exit
        if (player->position.x == MAZE_SIZE - 1 && player->position.y == MAZE_SIZE - 1) {
            printf("Player %d has reached the exit!\n", player->id);
            pthread_mutex_unlock(&maze_mutex);
            break;
        }

        // Get the player's current position
        int x = player->position.x;
        int y = player->position.y;

        // Get the possible moves for the player
        int possible_moves[4] = {0, 0, 0, 0};
        if (maze[x - 1][y] == ' ') possible_moves[0] = 1;
        if (maze[x + 1][y] == ' ') possible_moves[1] = 1;
        if (maze[x][y - 1] == ' ') possible_moves[2] = 1;
        if (maze[x][y + 1] == ' ') possible_moves[3] = 1;

        // Choose a random move
        int move = rand() % 4;
        while (!possible_moves[move]) {
            move = rand() % 4;
        }

        // Move the player
        switch (move) {
            case 0: player->position.x--; break;
            case 1: player->position.x++; break;
            case 2: player->position.y--; break;
            case 3: player->position.y++; break;
        }

        // Update the maze
        maze[x][y] = ' ';
        maze[player->position.x][player->position.y] = 'P';

        // Print the maze
        print_maze();

        // Signal that the player has moved
        pthread_cond_signal(&player_moved_condition);

        // Unlock the maze mutex
        pthread_mutex_unlock(&maze_mutex);

        // Sleep for a random amount of time
        usleep(rand() % 1000000);
    }

    return NULL;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the maze
    generate_maze();

    // Initialize the players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].id = i;
        players[i].position.x = 1;
        players[i].position.y = i + 1;
    }

    // Initialize the maze mutex
    pthread_mutex_init(&maze_mutex, NULL);

    // Initialize the player moved condition
    pthread_cond_init(&player_moved_condition, NULL);

    // Create the player threads
    pthread_t player_threads[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_create(&player_threads[i], NULL, player_thread, &players[i]);
    }

    // Join the player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(player_threads[i], NULL);
    }

    // Destroy the maze mutex
    pthread_mutex_destroy(&maze_mutex);

    // Destroy the player moved condition
    pthread_cond_destroy(&player_moved_condition);

    return 0;
}