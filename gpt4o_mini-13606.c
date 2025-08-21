//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOSTS 3

char board[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghost_x[GHOSTS], ghost_y[GHOSTS];
int score = 0;

void setup() {
    // Initialize the game board
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            board[i][j] = ' ';

    // Place Pac-Man
    pacman_x = HEIGHT / 2;
    pacman_y = WIDTH / 2;
    board[pacman_x][pacman_y] = 'P';

    // Place pellets
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == ' ' && (rand() % 5) == 0) {
                board[i][j] = '.';
            }
        }
    }

    // Place ghosts randomly
    for (int i = 0; i < GHOSTS; i++) {
        ghost_x[i] = rand() % HEIGHT;
        ghost_y[i] = rand() % WIDTH;
        board[ghost_x[i]][ghost_y[i]] = 'G';
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int result;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    result = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return result > 0 ? ch : 0;
}

void update_ghosts() {
    for (int i = 0; i < GHOSTS; i++) {
        int dir = rand() % 4; // Random directions
        int new_x = ghost_x[i], new_y = ghost_y[i];

        if (dir == 0 && new_x > 0) new_x--;          // Up
        else if (dir == 1 && new_x < HEIGHT - 1) new_x++; // Down
        else if (dir == 2 && new_y > 0) new_y--;     // Left
        else if (dir == 3 && new_y < WIDTH - 1) new_y++; // Right

        if (board[new_x][new_y] == ' ') {
            board[ghost_x[i]][ghost_y[i]] = ' '; // Clear old position
            ghost_x[i] = new_x;
            ghost_y[i] = new_y;
            board[ghost_x[i]][ghost_y[i]] = 'G'; // Update new position
        }
    }
}

void move_pacman(char direction) {
    int new_x = pacman_x, new_y = pacman_y;

    if (direction == 'w' && pacman_x > 0) new_x--; // Up
    else if (direction == 's' && pacman_x < HEIGHT - 1) new_x++; // Down
    else if (direction == 'a' && pacman_y > 0) new_y--; // Left
    else if (direction == 'd' && pacman_y < WIDTH - 1) new_y++; // Right

    if (board[new_x][new_y] == '.') {
        score++;
    } else if (board[new_x][new_y] == 'G') {
        printf("Game Over! You were caught by a ghost.\n");
        exit(0);
    }

    board[pacman_x][pacman_y] = ' '; // Clear old position
    pacman_x = new_x;
    pacman_y = new_y;
    board[pacman_x][pacman_y] = 'P'; // Update new position
}

int main() {
    srand(time(0));
    setup();

    while (1) {
        draw();
        if (kbhit()) {
            char ch = kbhit();
            move_pacman(ch);
        }
        update_ghosts();
        usleep(200000); // Slow down the loop
    }

    return 0;
}