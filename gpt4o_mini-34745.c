//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAP_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    int map[MAP_SIZE][MAP_SIZE];
    Position user_pos;
} GPS;

void initialize_map(GPS *gps) {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            gps->map[i][j] = 0; // 0 indicates empty space
        }
    }
    // Set up some obstacles
    gps->map[2][3] = 1; // 1 indicates an obstacle
    gps->map[4][5] = 1;
    gps->map[6][1] = 1;

    gps->user_pos.x = 0;
    gps->user_pos.y = 0;
}

void print_map(GPS *gps) {
    system("clear");
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            if (i == gps->user_pos.x && j == gps->user_pos.y) {
                printf("U ");
            } else if (gps->map[i][j] == 1) {
                printf("X "); // X indicates an obstacle
            } else {
                printf(". "); // . indicates free space
            }
        }
        printf("\n");
    }
}

int move_user(GPS *gps, int new_x, int new_y) {
    if (new_x < 0 || new_x >= MAP_SIZE || new_y < 0 || new_y >= MAP_SIZE) {
        printf("Move out of bounds!\n");
        return 0;
    }
    if (gps->map[new_x][new_y] == 1) {
        printf("There's an obstacle in the way!\n");
        return 0;
    }
    gps->user_pos.x = new_x;
    gps->user_pos.y = new_y;
    return 1;
}

void display_instructions() {
    printf("Welcome to the GPS Navigation Simulation!\n");
    printf("Commands: \n");
    printf("    w: Move Up\n");
    printf("    s: Move Down\n");
    printf("    a: Move Left\n");
    printf("    d: Move Right\n");
    printf("    q: Quit\n");
}

int main() {
    GPS gps;
    initialize_map(&gps);
    char command;

    display_instructions();

    while (1) {
        print_map(&gps);
        printf("Enter command: ");
        command = getchar();
        getchar(); // Consume the newline character

        switch (command) {
            case 'w':
                move_user(&gps, gps.user_pos.x - 1, gps.user_pos.y);
                break;
            case 's':
                move_user(&gps, gps.user_pos.x + 1, gps.user_pos.y);
                break;
            case 'a':
                move_user(&gps, gps.user_pos.x, gps.user_pos.y - 1);
                break;
            case 'd':
                move_user(&gps, gps.user_pos.x, gps.user_pos.y + 1);
                break;
            case 'q':
                printf("Exiting the simulation...\n");
                exit(0);
            default:
                printf("Invalid command. Please try again.\n");
        }
        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}