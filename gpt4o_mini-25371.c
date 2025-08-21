//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_INVADERS 5

typedef struct {
    int x, y;
    char symbol;
} Invader;

typedef struct {
    int x, y;
    char symbol;
} Player;

Invader invaders[MAX_INVADERS];
Player player;
int score = 0;
int gameOver = 0;

void initGame() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    player.symbol = '^';

    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders[i].x = i * 7 + 2;
        invaders[i].y = 1;
        invaders[i].symbol = '*';
    }
}

void draw() {
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("%c", player.symbol);
            } else {
                int invaderFound = 0;
                for (int k = 0; k < MAX_INVADERS; k++) {
                    if (i == invaders[k].y && j == invaders[k].x) {
                        printf("%c", invaders[k].symbol);
                        invaderFound = 1;
                    }
                }
                if (!invaderFound) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
    printf("Use 'a' to move left, 'd' to move right, and 'q' to quit.\n");
}

void updateInvaders() {
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders[i].y < HEIGHT) {
            invaders[i].y++;
            if (invaders[i].y == HEIGHT) {
                gameOver = 1;
            }
        }
    }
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

char getch() {
    char buf = 0;
    struct termios old = {0};
    
    if(tcgetattr(0, &old) < 0)
        perror ("tcsetattr()");
    old.c_lflag &= ~ICANON;
    old.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &old);
    
    if(read(0, &buf, 1) < 0)
        perror ("read()");
    
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;
    tcsetattr(0, TCSANOW, &old);
    
    return (buf);
}

void movePlayer(int direction) {
    if (player.x > 0 && direction == -1) {
        player.x--;
    }
    if (player.x < WIDTH - 1 && direction == 1) {
        player.x++;
    }
}

int main() {
    initGame();
    
    while (!gameOver) {
        draw();
        
        if (kbhit()) {
            char current = getch();
            if (current == 'a') {
                movePlayer(-1);
            } else if (current == 'd') {
                movePlayer(1);
            } else if (current == 'q') {
                break;
            }
        }
        
        updateInvaders();
        usleep(200000);
    }
    
    printf("Game Over! Your final score was: %d\n", score);
    return 0;
}