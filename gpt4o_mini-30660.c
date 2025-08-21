//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char maze[HEIGHT][WIDTH + 1] = {
    "###################",
    "#.....#.....#.....#",
    "#.###.#.###.#.###.#",
    "#.....#.....#.....#",
    "###.#####.###.###.#",
    "#.....#.....#.....#",
    "#.###.#.###.#.###.#",
    "#.....#.....#.....#",
    "###################"
};

int pacman_x = 1, pacman_y = 1;
char direction = ' ';

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", maze[i]);
    }
    printf("Pac-Man is here: (%d, %d)\n", pacman_x, pacman_y);
    printf("Use WASD to move.\n");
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

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update() {
    // Calculate new position
    int new_x = pacman_x;
    int new_y = pacman_y;

    if (direction == 'w') new_y--;
    else if (direction == 's') new_y++;
    else if (direction == 'a') new_x--;
    else if (direction == 'd') new_x++;

    // Check for collision with walls
    if (maze[new_y][new_x] != '#') {
        pacman_x = new_x;
        pacman_y = new_y;
    }
}

int main() {
    while (1) {
        draw();
        if (kbhit()) {
            direction = getchar();
            if (direction == 'q') break; // Quit game
        }
        update();
        usleep(200000); // Sleep for 200 ms
    }
    printf("Game Over!\n");
    return 0;
}