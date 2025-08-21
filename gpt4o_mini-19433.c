//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5

char grid[HEIGHT][WIDTH];
int player_pos = WIDTH / 2;

struct Enemy {
    int x, y;
};

struct Enemy enemies[NUM_ENEMIES];

void init_grid() {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = ' ';
}

void draw_grid() {
    system("clear"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++)
            putchar(grid[i][j]);
        putchar('\n');
    }
}

void place_player() {
    grid[HEIGHT - 1][player_pos] = '^';
}

void place_enemies() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = rand() % (WIDTH - 2);
        enemies[i].y = i + 1; // Stack enemies vertically
        grid[enemies[i].y][enemies[i].x] = 'M'; // 'M' for Monster!
    }
}

void remove_enemies() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        grid[enemies[i].y][enemies[i].x] = ' ';
    }
}

void update_enemies() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].y < HEIGHT - 1) {
            enemies[i].y++;
        } else {
            printf("Game Over! An enemy reached your base.\n");
            exit(0);
        }
    }
}

void place_enemies_on_grid() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        grid[enemies[i].y][enemies[i].x] = 'M';
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void move_player(int direction) {
    if (direction == 1 && player_pos < WIDTH - 1) {
        grid[HEIGHT - 1][player_pos] = ' '; // Clear previous pos
        player_pos++;
    } else if (direction == -1 && player_pos > 0) {
        grid[HEIGHT - 1][player_pos] = ' '; // Clear previous pos
        player_pos--;
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    place_enemies();
    while (1) {
        remove_enemies();
        update_enemies();
        place_enemies_on_grid();
        place_player();
        draw_grid();
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') move_player(-1);
            if (ch == 'd') move_player(1);
        }
        usleep(200000); // Control the game speed
    }
    return 0;
}