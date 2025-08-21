//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_PLAYERS 5
#define COLORS 7

char grid[HEIGHT][WIDTH];
pthread_mutex_t mutex;
int player_count = 0;

const char *color_codes[COLORS] = {
    "\033[0;30m", "\033[0;32m", "\033[0;33m", 
    "\033[0;34m", "\033[0;35m", "\033[0;36m", "\033[0;37m"
};

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = '.';
        }
    }
}

void print_grid() {
    pthread_mutex_lock(&mutex);
    printf("\033[H\033[J");  // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == '.')
                printf(". ");
            else
                printf("%s%c \033[0m", color_codes[(int)(grid[i][j] - '1')], grid[i][j]);
        }
        printf("\n");
    }
    pthread_mutex_unlock(&mutex);
}

void *player_actions(void *arg) {
    int player_id = *((int *)arg);
    char command[100];
    int x, y, color;

    while (1) {
        printf("Player %d, enter your command (x y c or 'exit' to quit): ", player_id);
        fgets(command, sizeof(command), stdin);
        if (strncmp(command, "exit", 4) == 0) {
            break;
        }
        sscanf(command, "%d %d %d", &x, &y, &color);
        
        if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH && color > 0 && color <= COLORS) {
            pthread_mutex_lock(&mutex);
            grid[x][y] = '0' + color; // Save the color in the grid
            pthread_mutex_unlock(&mutex);
            print_grid();
        } else {
            printf("Invalid input. Please try again.\n");
        }
    }
    
    pthread_mutex_lock(&mutex);
    player_count--;
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    int player_ids[MAX_PLAYERS];
    pthread_mutex_init(&mutex, NULL);
    initialize_grid();

    while (player_count < MAX_PLAYERS) {
        pthread_mutex_lock(&mutex);
        player_ids[player_count] = player_count + 1;
        player_count++;
        pthread_mutex_unlock(&mutex);
        
        if (pthread_create(&threads[player_ids[player_count - 1] - 1], NULL, player_actions, &player_ids[player_count - 1]) != 0) {
            perror("Failed to create thread");
            exit(1);
        }
        
        print_grid();
    }

    // Join threads
    for (int i = 0; i < player_count; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    printf("All players have exited. Final grid:\n");
    print_grid();
    return 0;
}