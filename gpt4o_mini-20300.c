//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOSTS 2
#define DOTS 10

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    char symbol;
} GameObject;

void initGame(GameObject *pacman, GameObject ghosts[], GameObject dots[], int *score);
void drawGame(GameObject *pacman, GameObject ghosts[], GameObject dots[], int score);
void updateGame(GameObject *pacman, GameObject ghosts[], GameObject dots[], int *score);
int kbhit(void);
char getch(void);
void movePacman(GameObject *pacman, char direction);
int checkCollision(GameObject ghosts[], GameObject pacman);
int checkDotCollision(GameObject dots[], GameObject *pacman, int *score);
void cleanup(GameObject ghosts[], GameObject dots[]);

int main() {
    GameObject pacman;
    GameObject ghosts[GHOSTS];
    GameObject dots[DOTS];
    int score = 0;

    initGame(&pacman, ghosts, dots, &score);

    while (1) {
        drawGame(&pacman, ghosts, dots, score);
        updateGame(&pacman, ghosts, dots, &score);
        usleep(200000);

        if (checkCollision(ghosts, pacman)) {
            printf("Game Over! Your final score is: %d\n", score);
            break;
        }
    }

    cleanup(ghosts, dots);
    return 0;
}

void initGame(GameObject *pacman, GameObject ghosts[], GameObject dots[], int *score) {
    pacman->position.x = 1;
    pacman->position.y = 1;
    pacman->symbol = 'P';

    srand(time(NULL));
    for (int i = 0; i < GHOSTS; ++i) {
        ghosts[i].position.x = rand() % (WIDTH - 2) + 1;
        ghosts[i].position.y = rand() % (HEIGHT - 2) + 1;
        ghosts[i].symbol = 'G';
    }

    for (int i = 0; i < DOTS; ++i) {
        dots[i].position.x = rand() % (WIDTH - 2) + 1;
        dots[i].position.y = rand() % (HEIGHT - 2) + 1;
        dots[i].symbol = '.';
    }

    *score = 0;
}

void drawGame(GameObject *pacman, GameObject ghosts[], GameObject dots[], int score) {
    system("clear");
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                printf("#");
            } else if (pacman->position.x == x && pacman->position.y == y) {
                printf("%c", pacman->symbol);
            } else {
                int ghost_found = 0;
                for (int i = 0; i < GHOSTS; ++i) {
                    if (ghosts[i].position.x == x && ghosts[i].position.y == y) {
                        printf("%c", ghosts[i].symbol);
                        ghost_found = 1;
                        break;
                    }
                }
                if (!ghost_found) {
                    int dot_found = 0;
                    for (int i = 0; i < DOTS; ++i) {
                        if (dots[i].position.x == x && dots[i].position.y == y) {
                            printf("%c", dots[i].symbol);
                            dot_found = 1;
                            break;
                        }
                    }
                    if (!dot_found) {
                        printf(" ");
                    }
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

void updateGame(GameObject *pacman, GameObject ghosts[], GameObject dots[], int *score) {
    if (kbhit()) {
        char direction = getch();
        movePacman(pacman, direction);
    }
    if (checkDotCollision(dots, pacman, score)) {
        for (int i = 0; i < DOTS; ++i) {
            if (dots[i].position.x == pacman->position.x && dots[i].position.y == pacman->position.y) {
                dots[i].position.x = -1; // Move dot out of bounds
                dots[i].position.y = -1;
                break;
            }
        }
    }
}

void movePacman(GameObject *pacman, char direction) {
    switch (direction) {
        case 'w': pacman->position.y--; break;
        case 's': pacman->position.y++; break;
        case 'a': pacman->position.x--; break;
        case 'd': pacman->position.x++; break;
    }
    if (pacman->position.x < 1) pacman->position.x = 1;
    if (pacman->position.x >= WIDTH - 1) pacman->position.x = WIDTH - 2;
    if (pacman->position.y < 1) pacman->position.y = 1;
    if (pacman->position.y >= HEIGHT - 1) pacman->position.y = HEIGHT - 2;
}

int checkCollision(GameObject ghosts[], GameObject pacman) {
    for (int i = 0; i < GHOSTS; ++i) {
        if (ghosts[i].position.x == pacman.position.x && ghosts[i].position.y == pacman.position.y) {
            return 1;
        }
    }
    return 0;
}

int checkDotCollision(GameObject dots[], GameObject *pacman, int *score) {
    for (int i = 0; i < DOTS; ++i) {
        if (dots[i].position.x == pacman->position.x && dots[i].position.y == pacman->position.y) {
            (*score)++;
            return 1;
        }
    }
    return 0;
}

void cleanup(GameObject ghosts[], GameObject dots[]) {
    // Additional cleanup if necessary
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

char getch(void) {
    int ch;
    struct termios oldt, newt;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}