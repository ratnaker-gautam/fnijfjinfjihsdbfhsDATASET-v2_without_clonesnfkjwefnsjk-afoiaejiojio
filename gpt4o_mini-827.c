//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_INVADERS 5

char garden[HEIGHT][WIDTH];
int playerPos = WIDTH / 2;
int invaders[MAX_INVADERS][2]; // Store invaders' positions
int numInvaders = 0;
int score = 0;

void initializeGarden() {
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            garden[y][x] = ' ';
        }
    }

    garden[HEIGHT-1][playerPos] = 'P'; // Player position
}

void addInvaders() {
    for(int i = 0; i < MAX_INVADERS; i++) {
        if(numInvaders < MAX_INVADERS) {
            invaders[numInvaders][0] = rand() % (WIDTH - 1);
            invaders[numInvaders][1] = 0; // Starts at the top
            numInvaders++;
        }
    }
}

void moveInvaders() {
    for(int i = 0; i < numInvaders; i++) {
        invaders[i][1]++;
    }
}

void drawGarden() {
    system("clear");
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            if ((y == HEIGHT - 1) && (x == playerPos)) {
                printf("P");
            } else if (garden[y][x] == ' ') {
                int isInvader = 0;
                for(int j = 0; j < numInvaders; j++) {
                    if (invaders[j][0] == x && invaders[j][1] == y) {
                        printf("V");
                        isInvader = 1;
                        break;
                    }
                }
                if (!isInvader) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetch(ch);
        return 1;
    }

    return 0;
}

void cleanUpInvaders() {
    for (int i = 0; i < numInvaders; i++) {
        if (invaders[i][1] >= HEIGHT) {
            // Remove invader and update score
            score++;
            for (int j = i; j < numInvaders - 1; j++) {
                invaders[j][0] = invaders[j + 1][0];
                invaders[j][1] = invaders[j + 1][1];
            }
            numInvaders--;
            i--; // Adjust index
        }
    }
}

void handleInput() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && playerPos > 0) {
            garden[HEIGHT-1][playerPos] = ' ';
            playerPos--;
        } else if (c == 'd' && playerPos < WIDTH - 1) {
            garden[HEIGHT-1][playerPos] = ' ';
            playerPos++;
        } else if (c == ' ') { // Space to shoot
            // Shoot logic can be added here if desired
        } else if (c == 'q') {
            exit(0); // Quit game
        }
    }
}

int main() {
    srand(time(NULL));
    initializeGarden();
    addInvaders();

    while (1) {
        drawGarden();
        handleInput();
        moveInvaders();
        cleanUpInvaders();

        if (numInvaders < MAX_INVADERS) {
            addInvaders();
        }

        usleep(500000); // Control game speed
    }

    return 0;
}