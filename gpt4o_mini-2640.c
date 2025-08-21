//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x, y;
} Position;

typedef struct {
    char grid[HEIGHT][WIDTH];
    Position player;
} Dungeon;

void initializeDungeon(Dungeon *dungeon) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon->grid[i][j] = '.';
        }
    }
    dungeon->player.x = WIDTH / 2;
    dungeon->player.y = HEIGHT / 2;
    dungeon->grid[dungeon->player.y][dungeon->player.x] = '@';
}

void generateWalls(Dungeon *dungeon) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if (rand() % 10 < 3 && dungeon->grid[i][j] == '.') { // Randomly place walls
                dungeon->grid[i][j] = '#';
            }
        }
    }
}

void renderDungeon(Dungeon *dungeon) {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(dungeon->grid[i][j]);
        }
        putchar('\n');
    }
}

void movePlayer(Dungeon *dungeon, int dx, int dy) {
    int newX = dungeon->player.x + dx;
    int newY = dungeon->player.y + dy;

    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && dungeon->grid[newY][newX] != '#') {
        dungeon->grid[dungeon->player.y][dungeon->player.x] = '.'; // Clear old position
        dungeon->player.x = newX;
        dungeon->player.y = newY;
        dungeon->grid[dungeon->player.y][dungeon->player.x] = '@'; // New position
    }
}

int main() {
    srand(time(NULL));
    Dungeon dungeon;
    initializeDungeon(&dungeon);
    generateWalls(&dungeon);

    char input;
    while (1) {
        renderDungeon(&dungeon);
        printf("Use WASD to move (q to quit): ");
        scanf(" %c", &input);

        if (input == 'q') {
            break;
        }

        switch (input) {
            case 'w': movePlayer(&dungeon, 0, -1); break; // Up
            case 'a': movePlayer(&dungeon, -1, 0); break; // Left
            case 's': movePlayer(&dungeon, 0, 1); break; // Down
            case 'd': movePlayer(&dungeon, 1, 0); break; // Right
            default: printf("Invalid input!\n"); break;
        }
    }

    printf("Thanks for playing!\n");
    return 0;
}