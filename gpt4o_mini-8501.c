//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOSTS 1

char board[HEIGHT][WIDTH];
int pac_x = 1, pac_y = 1;
int ghost_x[GHOSTS], ghost_y[GHOSTS];
int score = 0;

void setup_board() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                board[y][x] = '#'; // Wall
            } else {
                board[y][x] = '.'; // Dot
            }
        }
    }
    board[pac_y][pac_x] = 'P'; // Pac-Man's position
    score = 0;
}

void place_ghosts() {
    for (int i = 0; i < GHOSTS; i++) {
        ghost_x[i] = rand() % (WIDTH - 2) + 1;
        ghost_y[i] = rand() % (HEIGHT - 2) + 1;
        board[ghost_y[i]][ghost_x[i]] = 'G'; // Ghosts' position
    }
}

void display_board() {
    system("clear"); // Clear the terminal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", board[y][x]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void move_pacman(char direction) {
    board[pac_y][pac_x] = '.'; // Clear current position
    if (direction == 'w' && board[pac_y - 1][pac_x] != '#') pac_y--;
    if (direction == 's' && board[pac_y + 1][pac_x] != '#') pac_y++;
    if (direction == 'a' && board[pac_y][pac_x - 1] != '#') pac_x--;
    if (direction == 'd' && board[pac_y][pac_x + 1] != '#') pac_x++;
    
    // Check if Pac-Man eats a dot
    if (board[pac_y][pac_x] == '.') {
        score++;
    }
    
    board[pac_y][pac_x] = 'P'; // Update position
}

void move_ghosts() {
    for (int i = 0; i < GHOSTS; i++) {
        // Simple ghost movement towards Pac-Man
        if (pac_x > ghost_x[i]) ghost_x[i]++;
        else if (pac_x < ghost_x[i]) ghost_x[i]--;
        if (pac_y > ghost_y[i]) ghost_y[i]++;
        else if (pac_y < ghost_y[i]) ghost_y[i]--;
        
        // Check for collision
        if (pac_x == ghost_x[i] && pac_y == ghost_y[i]) {
            printf("Ghost caught you! Game Over!\n");
            exit(0);
        }
    }
}

int main() {
    srand(time(NULL));
    setup_board();
    place_ghosts();
    
    while (1) {
        display_board();
        if (kbhit()) {
            char c = getchar();
            move_pacman(c);
        }
        move_ghosts();
        usleep(200000); // Slow down the loop
    }
    
    return 0;
}