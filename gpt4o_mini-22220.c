//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 3

typedef struct {
    int x, y;
} Position;

Position pacman;
Position dots[100];
Position ghosts[MAX_GHOSTS];
int dotCount = 0;
int score = 0;
int game_over = 0;

void initGame() {
    pacman.x = 1;
    pacman.y = 1;

    for (int i = 0; i < 5; i++) {
        dots[i].x = rand() % (WIDTH - 2) + 1;
        dots[i].y = rand() % (HEIGHT - 2) + 1;
    }
    dotCount = 5;

    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].x = rand() % (WIDTH - 2) + 1;
        ghosts[i].y = rand() % (HEIGHT - 2) + 1;
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            if (pacman.x == x && pacman.y == y) {
                printf("P"); // Pac-Man
            } else {
                int dot_found = 0;
                for (int d = 0; d < dotCount; d++) {
                    if (dots[d].x == x && dots[d].y == y) {
                        printf("."); // dot
                        dot_found = 1;
                        break;
                    }
                }
                if (!dot_found) {
                    int ghost_found = 0;
                    for (int g = 0; g < MAX_GHOSTS; g++) {
                        if (ghosts[g].x == x && ghosts[g].y == y) {
                            printf("G"); // ghost
                            ghost_found = 1;
                            break;
                        }
                    }
                    if (!ghost_found) {
                        printf(" ");
                    }
                }
            }
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\nScore: %d\n", score);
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
    
    return (result > 0) ? ch : 0;
}

void updateGame() {
    for (int i = 0; i < dotCount; i++) {
        if (pacman.x == dots[i].x && pacman.y == dots[i].y) {
            score++;
            dots[i] = dots[dotCount - 1]; // Remove dot
            dotCount--;
            break;
        }
    }
    
    for (int i = 0; i < MAX_GHOSTS; i++) {
        if (pacman.x == ghosts[i].x && pacman.y == ghosts[i].y) {
            game_over = 1; // Game over
            break;
        }
    }
}

void moveGhosts() {
    for (int i = 0; i < MAX_GHOSTS; i++) {
        int direction = rand() % 4; // Randomly choose a direction
        switch (direction) {
            case 0: ghosts[i].y = (ghosts[i].y - 1 + HEIGHT) % HEIGHT; break;
            case 1: ghosts[i].x = (ghosts[i].x + 1) % WIDTH; break;
            case 2: ghosts[i].y = (ghosts[i].y + 1) % HEIGHT; break;
            case 3: ghosts[i].x = (ghosts[i].x - 1 + WIDTH) % WIDTH; break;
        }
    }
}

int main() {
    srand(time(NULL));
    initGame();

    while (!game_over) {
        draw();
        char input = kbhit();
        switch (input) {
            case 'w': pacman.y = (pacman.y - 1 + HEIGHT) % HEIGHT; break;
            case 's': pacman.y = (pacman.y + 1) % HEIGHT; break;
            case 'a': pacman.x = (pacman.x - 1 + WIDTH) % WIDTH; break;
            case 'd': pacman.x = (pacman.x + 1) % WIDTH; break;
        }
        
        updateGame();
        moveGhosts();
        usleep(200000); // Sleep for a short moment
    }

    printf("Game Over! Your final score is %d. Keep smiling! 😊 \n", score);
    return 0;
}