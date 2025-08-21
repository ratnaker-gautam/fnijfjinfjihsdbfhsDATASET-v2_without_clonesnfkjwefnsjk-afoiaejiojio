//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define GRID_SIZE 10
#define NUM_PLAYERS 2

typedef struct {
    int id;
    int x, y;
    pthread_mutex_t mutex;
} Robot;

typedef struct {
    Robot *robot;
    char *commands;
} PlayerArgs;

void *move_robot(void *args) {
    PlayerArgs *player_args = (PlayerArgs *) args;
    Robot *robot = player_args->robot;
    char *commands = player_args->commands;

    for (int i = 0; commands[i] != '\0'; ++i) {
        pthread_mutex_lock(&robot->mutex);
        switch (commands[i]) {
            case 'w': // Move Up
                if (robot->x > 0) robot->x--;
                break;
            case 's': // Move Down
                if (robot->x < GRID_SIZE - 1) robot->x++;
                break;
            case 'a': // Move Left
                if (robot->y > 0) robot->y--;
                break;
            case 'd': // Move Right
                if (robot->y < GRID_SIZE - 1) robot->y++;
                break;
            default:
                printf("Invalid command from Player %d\n", robot->id);
        }
        pthread_mutex_unlock(&robot->mutex);
        
        // Display the grid after movement
        printf("Player %d => Robot Position: (%d, %d)\n", robot->id, robot->x, robot->y);
        display_grid();
        sleep(1);
    }

    return NULL;
}

void display_grid(Robot robots[]) {
    char grid[GRID_SIZE][GRID_SIZE];

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }
    
    for (int i = 0; i < NUM_PLAYERS; i++) {
        grid[robots[i].x][robots[i].y] = 'R';
    }

    printf("\nGrid State:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    pthread_t threads[NUM_PLAYERS];
    Robot robots[NUM_PLAYERS];
    PlayerArgs player_args[NUM_PLAYERS];

    // Initialize robots
    for (int i = 0; i < NUM_PLAYERS; i++) {
        robots[i].id = i + 1;
        robots[i].x = rand() % GRID_SIZE;
        robots[i].y = rand() % GRID_SIZE;
        pthread_mutex_init(&robots[i].mutex, NULL);
    }

    // Command strings for each player
    char *commands[NUM_PLAYERS] = {
        "wsdawd", // Player 1 Commands
        "sadws"   // Player 2 Commands
    };

    // Create threads for each player to control their robots
    for (int i = 0; i < NUM_PLAYERS; i++) {
        player_args[i].robot = &robots[i];
        player_args[i].commands = commands[i];
        pthread_create(&threads[i], NULL, move_robot, &player_args[i]);
    }
    
    // Wait for all threads to finish
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_mutex_destroy(&robots[i].mutex);
    }
    
    return 0;
}