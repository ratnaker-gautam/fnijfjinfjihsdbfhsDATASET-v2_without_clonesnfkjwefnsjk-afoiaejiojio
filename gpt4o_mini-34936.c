//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_MONSTERS 5
#define TREASURE 'T'
#define MONSTER 'M'
#define EMPTY ' '
#define PLAYER 'P'
#define PLAYER_START_X 1
#define PLAYER_START_Y 1

typedef struct {
    int x, y;
    int alive;
} Monster;

char dungeon[HEIGHT][WIDTH];
int player_x = PLAYER_START_X;
int player_y = PLAYER_START_Y;
Monster monsters[MAX_MONSTERS];

void initialize_dungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon[i][j] = EMPTY;
        }
    }
}

void generate_monsters() {
    int count = 0;
    while (count < MAX_MONSTERS) {
        int x = rand() % (WIDTH - 2) + 1; // Avoid walls
        int y = rand() % (HEIGHT - 2) + 1; // Avoid walls
        if (dungeon[y][x] == EMPTY) {
            dungeon[y][x] = MONSTER;
            monsters[count].x = x;
            monsters[count].y = y;
            monsters[count].alive = 1;
            count++;
        }
    }
}

void place_treasure() {
    int x = rand() % (WIDTH - 2) + 1;
    int y = rand() % (HEIGHT - 2) + 1;
    while (dungeon[y][x] != EMPTY) {
        x = rand() % (WIDTH - 2) + 1;
        y = rand() % (HEIGHT - 2) + 1;
    }
    dungeon[y][x] = TREASURE;
}

void draw_dungeon() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player_y && j == player_x) {
                printf("%c", PLAYER);
            } else {
                printf("%c", dungeon[i][j]);
            }
        }
        printf("\n");
    }
}

void move_player(char direction) {
    switch (direction) {
        case 'w': if (player_y > 0) player_y--; break;
        case 's': if (player_y < HEIGHT - 1) player_y++; break;
        case 'a': if (player_x > 0) player_x--; break;
        case 'd': if (player_x < WIDTH - 1) player_x++; break;
    }
}

void check_monster_encounters() {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        if (monsters[i].alive && player_x == monsters[i].x && player_y == monsters[i].y) {
            printf("A monster appears! You're in danger!\n");
            usleep(1000000); // Wait for a second to simulate encounter
            monsters[i].alive = 0; // Monster is defeated for simplicity
            dungeon[monsters[i].y][monsters[i].x] = EMPTY;
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_dungeon();
    generate_monsters();
    place_treasure();
    
    char input;
    while (1) {
        draw_dungeon();
        check_monster_encounters();
        printf("Press wasd to move, q to quit: ");
        input = getchar();
        getchar(); // Consume newline character
        if (input == 'q') break;
        
        move_player(input);
    }

    printf("Game Over!\n");
    return 0;
}