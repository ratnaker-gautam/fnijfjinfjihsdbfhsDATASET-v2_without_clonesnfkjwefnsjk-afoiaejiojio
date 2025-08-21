//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 10
#define HEIGHT 10
#define TREASURE_COUNT 5
#define WALL_COUNT 10

typedef struct {
    int x;
    int y;
} Position;

char map[HEIGHT][WIDTH];
Position player = {1, 1};

void initialize_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = '.';
        }
    }

    // Place walls
    for (int i = 0; i < WALL_COUNT; i++) {
        int x = rand() % (WIDTH - 2) + 1;
        int y = rand() % (HEIGHT - 2) + 1;
        if (map[y][x] == '.') {
            map[y][x] = '#';
        } else {
            i--;
        }
    }

    // Place treasures
    for (int i = 0; i < TREASURE_COUNT; i++) {
        int x = rand() % (WIDTH - 2) + 1;
        int y = rand() % (HEIGHT - 2) + 1;
        if (map[y][x] == '.') {
            map[y][x] = '$';
        } else {
            i--;
        }
    }
}

void display_map() {
    system("clear"); // Clear the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("P "); // Player
            } else {
                printf("%c ", map[i][j]);
            }
        }
        printf("\n");
    }
}

void move_player(char direction) {
    int new_x = player.x;
    int new_y = player.y;

    switch(direction) {
        case 'w': new_y--; break; // Up
        case 's': new_y++; break; // Down
        case 'a': new_x--; break; // Left
        case 'd': new_x++; break; // Right
    }

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
        if (map[new_y][new_x] != '#') { // Check for walls
            player.x = new_x;
            player.y = new_y;
            if (map[new_y][new_x] == '$') {
                printf("\nYou found a treasure!\n");
                map[new_y][new_x] = '.'; // Remove treasure after collecting
            }
        } else {
            printf("Can't move in that direction!\n");
        }
    } else {
        printf("Out of bounds!\n");
    }
}

int main() {
    srand(time(NULL));
    initialize_map();
    
    char input;
    while (1) {
        display_map();
        printf("Enter move (w/a/s/d) or 'q' to quit: ");
        input = getchar(); 
        while (getchar() != '\n'); // Clear the input buffer
        
        if (input == 'q') {
            break; // Exit the game
        }
        move_player(input);
    }

    printf("Thank you for playing!\n");
    return 0;
}