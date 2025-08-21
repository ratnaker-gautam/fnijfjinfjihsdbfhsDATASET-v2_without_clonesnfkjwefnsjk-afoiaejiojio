//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char grid[HEIGHT][WIDTH];
int pacman_x = 1, pacman_y = 1;
int score = 0;

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = '#'; // Wall
            } else {
                grid[i][j] = (rand() % 10 < 3) ? '.' : ' '; // Dots
            }
        }
    }
    grid[pacman_y][pacman_x] = 'P'; // Pac-Man
}

void draw_grid() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
    printf("Use W(UP), A(LEFT), S(DOWN), D(RIGHT) to move!\n");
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

void move_pacman(char direction) {
    grid[pacman_y][pacman_x] = ' '; // Clear current position
    if (direction == 'w' && grid[pacman_y - 1][pacman_x] != '#') pacman_y--;
    else if (direction == 's' && grid[pacman_y + 1][pacman_x] != '#') pacman_y++;
    else if (direction == 'a' && grid[pacman_y][pacman_x - 1] != '#') pacman_x--;
    else if (direction == 'd' && grid[pacman_y][pacman_x + 1] != '#') pacman_x++;
    // Collect dot and increase score
    if (grid[pacman_y][pacman_x] == '.') {
        score += 10;
    }
    grid[pacman_y][pacman_x] = 'P'; // Set new position
}

int main() {
    initialize_grid();
    while (1) {
        draw_grid();
        if (kbhit()) {
            char move = getchar();
            if (move == 'q') {
                printf("Pac-Man has decided to retire. Game Over!\n");
                break;
            }
            move_pacman(move);
        }
        usleep(200000); // Control game speed
    }
    return 0;
}