//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_GEMS 5
#define NUM_DRAGONS 3

char maze[HEIGHT][WIDTH];
int knight_x, knight_y;
int score = 0;

void initialize_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                maze[i][j] = '#'; // Wall
            } else {
                maze[i][j] = ' '; // Empty space
            }
        }
    }

    // Place gems
    for (int g = 0; g < NUM_GEMS; g++) {
        int x, y;
        do {
            x = rand() % (HEIGHT - 2) + 1;
            y = rand() % (WIDTH - 2) + 1;
        } while (maze[x][y] != ' ');

        maze[x][y] = 'G'; // Gem
    }

    // Place dragons
    for (int d = 0; d < NUM_DRAGONS; d++) {
        int x, y;
        do {
            x = rand() % (HEIGHT - 2) + 1;
            y = rand() % (WIDTH - 2) + 1;
        } while (maze[x][y] != ' ');

        maze[x][y] = 'D'; // Dragon
    }

    // Place knight
    knight_x = HEIGHT / 2;
    knight_y = WIDTH / 2;
    maze[knight_x][knight_y] = 'K'; // Knight
}

void display_maze() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit() {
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

void move_knight(int dx, int dy) {
    int new_x = knight_x + dx;
    int new_y = knight_y + dy;

    if (maze[new_x][new_y] == ' ') {
        maze[knight_x][knight_y] = ' ';
        knight_x = new_x;
        knight_y = new_y;
        maze[knight_x][knight_y] = 'K'; // Update knight position
    } else if (maze[new_x][new_y] == 'G') {
        maze[knight_x][knight_y] = ' ';
        knight_x = new_x;
        knight_y = new_y;
        maze[knight_x][knight_y] = 'K';
        score++;
        printf("You collected a gem!\n");
        sleep(2);
    } else if (maze[new_x][new_y] == 'D') {
        printf("You were caught by a dragon! Game Over!\n");
        exit(0);
    }
}

int main() {
    srand(time(NULL));
    initialize_maze();

    char input;
    while (1) {
        display_maze();
        printf("Move the knight (WASD): ");
        if (kbhit()) {
            input = getchar();
            switch (input) {
                case 'w': move_knight(-1, 0); break; // Up
                case 's': move_knight(1, 0); break;  // Down
                case 'a': move_knight(0, -1); break; // Left
                case 'd': move_knight(0, 1); break;  // Right
            }
        }
        usleep(100000); // Reduce CPU usage
    }

    return 0;
}