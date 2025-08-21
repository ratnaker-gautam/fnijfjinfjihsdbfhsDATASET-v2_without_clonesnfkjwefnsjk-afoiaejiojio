//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10

char grid[HEIGHT][WIDTH];
int pacmanX, pacmanY;
int score = 0;
int ghostX, ghostY;

void initGame();
void draw();
void processInput(char input);
void moveGhost();
int kbhit();
char getch();
void checkCollision();
void updateScore();

int main() {
    initGame();
    while (1) {
        draw();
        if (kbhit()) {
            char input = getch();
            processInput(input);
        }
        moveGhost();
        checkCollision();
        usleep(100000);
    }
    return 0;
}

void initGame() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
    pacmanX = 1;
    pacmanY = 1;
    ghostX = WIDTH - 2;
    ghostY = HEIGHT - 2;
    grid[pacmanY][pacmanX] = 'P';
    grid[ghostY][ghostX] = 'G';
    
    // Fill grid with dots
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == ' ') {
                grid[i][j] = '.';
            }
        }
    }
}

void draw() {
    system("clear");
    printf("Score: %d\n", score);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
    printf("\nUse WASD to move\n");
}

void processInput(char input) {
    grid[pacmanY][pacmanX] = ' '; // Clear current position
    if (input == 'w' && pacmanY > 0) pacmanY--; // Up
    else if (input == 's' && pacmanY < HEIGHT - 1) pacmanY++; // Down
    else if (input == 'a' && pacmanX > 0) pacmanX--; // Left
    else if (input == 'd' && pacmanX < WIDTH - 1) pacmanX++; // Right

    updateScore(); // Update score with dots collected
    grid[pacmanY][pacmanX] = 'P'; // Update new position
}

void moveGhost() {
    // Simple ghost movement logic
    if (ghostX > pacmanX) ghostX--;
    else if (ghostX < pacmanX) ghostX++;
    if (ghostY > pacmanY) ghostY--;
    else if (ghostY < pacmanY) ghostY++;
    grid[ghostY][ghostX] = 'G'; // Update ghost position 
}

void checkCollision() {
    if (pacmanY == ghostY && pacmanX == ghostX) {
        printf("Game Over! Final Score: %d\n", score);
        exit(0);
    }
}

void updateScore() {
    if (grid[pacmanY][pacmanX] == '.') {
        score++;
        grid[pacmanY][pacmanX] = ' '; // Clear dot after collecting
    }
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