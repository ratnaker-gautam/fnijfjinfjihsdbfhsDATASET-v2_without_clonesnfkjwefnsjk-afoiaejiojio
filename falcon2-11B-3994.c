//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

// Global constants
#define ROWS 30
#define COLS 80
#define CHARS_PER_ROOM 20
#define WALL_CHAR '#'
#define FLOOR_CHAR '.'
#define OBJECT_CHAR 'O'
#define END_CHAR '!'

// Global variables
int current_x;
int current_y;
int width;
int height;
char* map[ROWS][COLS];
char* objects[ROWS][COLS];
bool is_alive = true;
bool is_end_reached = false;

// Function prototypes
void generate_map();
void print_map();
void move_player();
void print_objects();
void check_end_condition();
void play_again();

int main() {
    srand(time(NULL)); // Initialize random seed

    // Generate map
    generate_map();

    // Print map
    printf("MAP:\n");
    print_map();

    // Print objects
    printf("\nOBJECT(S):\n");
    print_objects();

    // Game loop
    while (is_alive) {
        // Move player
        move_player();

        // Print map
        printf("\nMAP:\n");
        print_map();

        // Print objects
        printf("\nOBJECT(S):\n");
        print_objects();

        // Check end condition
        check_end_condition();
    }

    // Print end message
    printf("GAME OVER!\n");

    // Play again?
    play_again();

    return 0;
}

void generate_map() {
    width = COLS - 1;
    height = ROWS - 1;

    // Generate walls
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (i == 0 || i == height - 1 || j == 0 || j == width - 1) {
                map[i][j] = WALL_CHAR;
            } else {
                map[i][j] = FLOOR_CHAR;
            }
        }
    }

    // Generate objects
    srand(time(NULL));
    int object_x = rand() % width;
    int object_y = rand() % height;
    while (object_x == current_x || object_y == current_y) {
        object_x = rand() % width;
        object_y = rand() % height;
    }
    objects[object_y][object_x] = (char*) malloc(sizeof(char));
    *objects[object_y][object_x] = OBJECT_CHAR;
}

void print_map() {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (map[i][j] == WALL_CHAR) {
                printf("%c", WALL_CHAR);
            } else if (map[i][j] == FLOOR_CHAR) {
                printf("%c", FLOOR_CHAR);
            }
        }
        printf("\n");
    }
}

void print_objects() {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (objects[i][j]!= NULL) {
                printf("%c", OBJECT_CHAR);
            }
        }
        printf("\n");
    }
}

void move_player() {
    if (map[current_y][current_x] == WALL_CHAR) {
        return;
    }
    if (map[current_y + 1][current_x]!= WALL_CHAR && map[current_y + 1][current_x]!= OBJECT_CHAR) {
        current_y++;
    }
    if (map[current_y - 1][current_x]!= WALL_CHAR && map[current_y - 1][current_x]!= OBJECT_CHAR) {
        current_y--;
    }
    if (map[current_y][current_x + 1]!= WALL_CHAR && map[current_y][current_x + 1]!= OBJECT_CHAR) {
        current_x++;
    }
    if (map[current_y][current_x - 1]!= WALL_CHAR && map[current_y][current_x - 1]!= OBJECT_CHAR) {
        current_x--;
    }
}

void check_end_condition() {
    if (map[current_y][current_x] == END_CHAR) {
        is_end_reached = true;
    }
}

void play_again() {
    char choice;
    printf("Play again? (y/n): ");
    scanf("%c", &choice);
    if (choice == 'y') {
        is_alive = true;
    } else {
        is_alive = false;
    }
}