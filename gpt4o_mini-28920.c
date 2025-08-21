//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define DOT '.'
#define PLAYER 'P'
#define GHOST 'G'
#define EMPTY ' '

char grid[HEIGHT][WIDTH];
int player_x = 1, player_y = 1;
int ghost_x = 5, ghost_y = 5;
int dots_collected = 0;
int total_dots = 0;

struct termios orig_termios;

void reset_terminal_mode() {
    tcsetattr(0, TCSANOW, &orig_termios);
}

void set_conio_terminal_mode() {
    tcgetattr(0, &orig_termios);
    atexit(reset_terminal_mode);
    struct termios new_termios = orig_termios;
    new_termios.c_lflag &= ~ICANON & ~ECHO;
    tcsetattr(0, TCSANOW, &new_termios);
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(0, &oldt);
    newt = oldt;
    
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = '#'; // Wall
            } else {
                grid[i][j] = EMPTY;
                if (rand() % 5 == 0) { // Randomly place dots
                    grid[i][j] = DOT;
                    total_dots++;
                }
            }
        }
    }
    grid[player_y][player_x] = PLAYER; // Place player
    grid[ghost_y][ghost_x] = GHOST; // Place ghost
}

void draw_grid() {
    system("clear"); // Clear the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    printf("Dots collected: %d/%d\n", dots_collected, total_dots);
}

void move_ghost() {
    int direction = rand() % 4; // Random ghost movement
    int next_x = ghost_x, next_y = ghost_y;

    switch (direction) {
        case 0: next_x--; break; // Move left
        case 1: next_x++; break; // Move right
        case 2: next_y--; break; // Move up
        case 3: next_y++; break; // Move down
    }

    if (grid[next_y][next_x] != '#' && grid[next_y][next_x] != GHOST) {
        grid[ghost_y][ghost_x] = EMPTY; // Clear old ghost position
        ghost_x = next_x;
        ghost_y = next_y;
        grid[ghost_y][ghost_x] = GHOST; // Place ghost in new position
    }
}

void update_player(char input) {
    int next_x = player_x, next_y = player_y;

    switch (input) {
        case 'w': next_y--; break; // Move up
        case 's': next_y++; break; // Move down
        case 'a': next_x--; break; // Move left
        case 'd': next_x++; break; // Move right
    }

    if (grid[next_y][next_x] != '#' && grid[next_y][next_x] != GHOST) {
        if (grid[next_y][next_x] == DOT) {
            dots_collected++;
        }
        grid[player_y][player_x] = EMPTY; // Clear old position
        player_x = next_x;
        player_y = next_y;
        grid[player_y][player_x] = PLAYER; // Place player in new position
    }
}

int main() {
    srand(time(NULL)); 
    set_conio_terminal_mode();
    init_grid();
    
    while (1) {
        draw_grid();
        if (kbhit()) {
            char input = getchar();
            if (input == 'q') break; // Quit
            update_player(input);
        }
        move_ghost();
        if (player_x == ghost_x && player_y == ghost_y) {
            draw_grid();
            printf("Game Over! You were caught by the ghost!\n");
            break;
        }
        usleep(200000); // Control speed
    }
    return 0;
}