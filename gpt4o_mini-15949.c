//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define TREASURE '•'
#define MONSTER 'M'
#define EMPTY ' '
#define KNIGHT 'K'

char dungeon[HEIGHT][WIDTH];
int knight_x, knight_y;
int treasures = 0;
int monsters = 3;

void setupDungeon() {
    // Fill dungeon with empty spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            dungeon[i][j] = EMPTY;
        }
    }
    
    // Place treasures randomly
    for (int i = 0; i < 5; i++) {
        int x, y;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        } while (dungeon[x][y] != EMPTY);
        dungeon[x][y] = TREASURE;
    }
    
    // Place monsters randomly
    for (int i = 0; i < monsters; i++) {
        int x, y;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        } while (dungeon[x][y] != EMPTY);
        dungeon[x][y] = MONSTER;
    }
    
    // Place the knight
    knight_x = HEIGHT / 2;
    knight_y = WIDTH / 2;
    dungeon[knight_x][knight_y] = KNIGHT;
}

void drawDungeon() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", dungeon[i][j]);
        }
        printf("\n");
    }
    printf("Treasures collected: %d\n", treasures);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int c = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }

    return 0;
}

void moveKnight(char direction) {
    int new_x = knight_x;
    int new_y = knight_y;

    switch (direction) {
        case 'w': new_x--; break; // Up
        case 's': new_x++; break; // Down
        case 'a': new_y--; break; // Left
        case 'd': new_y++; break; // Right
    }

    // Check boundaries
    if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
        if (dungeon[new_x][new_y] == TREASURE) {
            treasures++;
        }
        dungeon[knight_x][knight_y] = EMPTY; // Leave previous position
        knight_x = new_x;
        knight_y = new_y;
        dungeon[knight_x][knight_y] = KNIGHT; // Move knight to new position
    }
}

int main() {
    srand(time(NULL));
    setupDungeon();

    while (1) {
        drawDungeon();

        if (kbhit()) {
            char input = getchar();
            if (input == 'q') break; // Quit
            moveKnight(input);
        }

        // Here you typically handle monster movement
        // For this example, we won't simulate it
        usleep(100000); // Slow down the game a bit
    }

    printf("Game over! You collected %d treasures.\n", treasures);
    return 0;
}