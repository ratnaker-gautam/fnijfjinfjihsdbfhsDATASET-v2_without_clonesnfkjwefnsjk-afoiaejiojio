//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Global variables
int player_x = 0, player_y = 0;
int map[10][10];

// Function to print the map
void print_map() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (player_x == i && player_y == j) {
                printf("@");
            } else {
                printf("%d", map[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to handle player movement
void *handle_movement(void *args) {
    while (1) {
        char input = getchar();
        switch (input) {
            case 'w':
                if (player_y > 0) {
                    player_y--;
                }
                break;
            case 's':
                if (player_y < 9) {
                    player_y++;
                }
                break;
            case 'a':
                if (player_x > 0) {
                    player_x--;
                }
                break;
            case 'd':
                if (player_x < 9) {
                    player_x++;
                }
                break;
        }
        print_map();
    }
    return NULL;
}

// Main function
int main() {
    // Initialize the map
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            map[i][j] = rand() % 10;
        }
    }

    // Create a thread to handle player movement
    pthread_t movement_thread;
    pthread_create(&movement_thread, NULL, handle_movement, NULL);

    // Main thread waits for player input
    getchar();

    // Cancel the movement thread
    pthread_cancel(movement_thread);
    pthread_join(movement_thread, NULL);

    return 0;
}