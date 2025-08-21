//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10
#define MAX_PLAYERS 4

typedef struct {
    int id;
    int x;
    int y;
} Vehicle;

Vehicle vehicles[MAX_PLAYERS];
pthread_mutex_t lock;

void* control_vehicle(void* arg) {
    Vehicle* v = (Vehicle*)arg;
    char command;

    while(1) {
        printf("Player %d, enter command (w/a/s/d to move, q to quit): ", v->id);
        command = getchar();

        // Clear buffer
        while (getchar() != '\n');

        if (command == 'q') {
            printf("Player %d has exited.\n", v->id);
            break;
        }

        pthread_mutex_lock(&lock);
        switch(command) {
            case 'w':
                if (v->y > 0)
                    v->y--;
                break;
            case 's':
                if (v->y < GRID_SIZE - 1)
                    v->y++;
                break;
            case 'a':
                if (v->x > 0)
                    v->x--;
                break;
            case 'd':
                if (v->x < GRID_SIZE - 1)
                    v->x++;
                break;
            default:
                printf("Invalid command!\n");
                break;
        }
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void draw_grid() {
    system("clear");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int found = 0;
            for (int k = 0; k < MAX_PLAYERS; k++) {
                if (vehicles[k].x == j && vehicles[k].y == i) {
                    printf("%d ", vehicles[k].id);
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    pthread_mutex_init(&lock, NULL);
    
    // Initialize vehicle positions
    for (int i = 0; i < MAX_PLAYERS; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].x = rand() % GRID_SIZE;
        vehicles[i].y = rand() % GRID_SIZE;
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (pthread_create(&threads[i], NULL, control_vehicle, (void*)&vehicles[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    while (1) {
        draw_grid();
        sleep(1);
    }

    // Join threads before exiting (cleanup)
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}