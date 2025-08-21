//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <ctype.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 3

char maze[HEIGHT][WIDTH + 1] = {
    "###################",
    "#........#........#",
    "#.###.###.###.###.#",
    "#...#.........#...#",
    "###.#####.###.###.#",
    "#.........#...#...#",
    "#.###.###.#.###.###",
    "#...#.....#...#...#",
    "#.###.###.###.###.#",
    "#........#........#",
    "###################",
};

typedef struct {
    int x;
    int y;
} Entity;

Entity pacman;
Entity ghosts[MAX_GHOSTS];
int ghostCount = 0;
int score = 0;
int gameOver = 0;

void setup() {
    pacman.x = 1;
    pacman.y = 1;
    
    srand(time(NULL));
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].x = rand() % (WIDTH - 2) + 1;
        ghosts[i].y = rand() % (HEIGHT - 2) + 1;
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", maze[i]);
    }
    printf("Score: %d\n", score);
}

void moveGhosts() {
    for (int i = 0; i < ghostCount; i++) {
        int direction = rand() % 4;
        int newX = ghosts[i].x;
        int newY = ghosts[i].y;
        
        if (direction == 0 && maze[newY-1][newX] != '#') newY--; // Up
        if (direction == 1 && maze[newY+1][newX] != '#') newY++; // Down
        if (direction == 2 && maze[newY][newX-1] != '#') newX--; // Left
        if (direction == 3 && maze[newY][newX+1] != '#') newX++; // Right
        
        ghosts[i].x = newX;
        ghosts[i].y = newY;
        
        // Check for collision
        if (pacman.x == ghosts[i].x && pacman.y == ghosts[i].y) {
            gameOver = 1;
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

void processInput(char input) {
    int newX = pacman.x;
    int newY = pacman.y;

    if (input == 'w' && maze[newY - 1][newX] != '#') newY--;
    if (input == 's' && maze[newY + 1][newX] != '#') newY++;
    if (input == 'a' && maze[newY][newX - 1] != '#') newX--;
    if (input == 'd' && maze[newY][newX + 1] != '#') newX++;
    
    if (maze[newY][newX] == '.') {
        score++;
    }
    
    pacman.x = newX;
    pacman.y = newY;
}

int main() {
    setup();
    ghostCount = MAX_GHOSTS;
    
    while (!gameOver) {
        draw();
        moveGhosts();
        
        if (kbhit()) {
            char input = getchar();
            input = tolower(input);
            processInput(input);
        }
        
        usleep(200000); // Sleep for a short time to control speed
    }
    
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}