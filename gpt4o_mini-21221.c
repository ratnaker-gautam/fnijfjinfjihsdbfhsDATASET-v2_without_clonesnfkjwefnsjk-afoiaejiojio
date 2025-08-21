//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 2

char maze[HEIGHT][WIDTH + 1] = {
    "##################",
    "#..........#.....#",
    "#.####.#####.###.#",
    "#......#........#",
    "#####.#######.###.#",
    "#...............#",
    "#.###.#####.###.#",
    "#........#......#",
    "###########.#####",
    "##################"
};

int pacman_x = 1, pacman_y = 1;
int ghost_x[GHOST_COUNT] = {18, 2};
int ghost_y[GHOST_COUNT] = {1, 8};
int score = 0;

void clear_screen() {
    printf("\033[H\033[J");
}

void draw_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        printf("%s\n", maze[y]);
    }
}

void draw_pacman() {
    printf("\033[%d;%dH@", pacman_y, pacman_x);
}

void draw_ghosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        printf("\033[%d;%dH§", ghost_y[i], ghost_x[i]);
    }
}

void place_food() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == '.') {
                maze[y][x] = '*'; // Place food
            }
        }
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
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

char getch() {
    int ch = getchar();
    return ch;
}

void move_ghosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (pacman_x < ghost_x[i]) ghost_x[i]--;
        else if (pacman_x > ghost_x[i]) ghost_x[i]++;
        
        if (pacman_y < ghost_y[i]) ghost_y[i]--;
        else if (pacman_y > ghost_y[i]) ghost_y[i]++;
    }
}

int is_collision() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (pacman_x == ghost_x[i] && pacman_y == ghost_y[i]) return 1;
    }
    return 0;
}

void update_game() {
    if (maze[pacman_y][pacman_x] == '*') {
        maze[pacman_y][pacman_x] = ' '; // Consume food
        score++;
    }
}

int main() {
    clear_screen();
    place_food();
    
    while (1) {
        clear_screen();
        draw_maze();
        printf("Score: %d\n", score);
        draw_pacman();
        draw_ghosts();
        
        if (is_collision()) {
            printf("Game Over! Your score: %d\n", score);
            break;
        }
        
        if (kbhit()) {
            char ch = getch();
            if (ch == 'w' && maze[pacman_y - 1][pacman_x] != '#') pacman_y--;
            else if (ch == 's' && maze[pacman_y + 1][pacman_x] != '#') pacman_y++;
            else if (ch == 'a' && maze[pacman_y][pacman_x - 1] != '#') pacman_x--;
            else if (ch == 'd' && maze[pacman_y][pacman_x + 1] != '#') pacman_x++;
        }
        
        move_ghosts();
        update_game();
        usleep(100000); // Delay for 0.1 seconds
    }

    return 0;
}