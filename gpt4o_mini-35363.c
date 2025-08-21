//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_COUNT 5

char screen[HEIGHT][WIDTH + 1];

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    int x;
    int y;
    int alive;
} Alien;

Player player;
Alien aliens[ALIEN_COUNT];

void init();
void draw();
void input();
void logic();
void gameOver();
int kbhit();
char getch();

int main() {
    init();
    while (1) {
        draw();
        input();
        logic();
        usleep(30000); // Control game speed
    }
    return 0;
}

void init() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < ALIEN_COUNT; i++) {
        aliens[i].x = i * 6 + 2;
        aliens[i].y = 1;
        aliens[i].alive = 1;
    }

    system("clear");
}

void draw() {
    // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0';
    }

    // Draw player
    screen[player.y][player.x] = '^';

    // Draw aliens
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i].alive) {
            screen[aliens[i].y][aliens[i].x] = '*';
        }
    }

    // Draw the screen
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

void input() {
    if (kbhit()) {
        char current = getch();
        if (current == 'a' && player.x > 0) {
            player.x--;
        }
        if (current == 'd' && player.x < WIDTH - 1) {
            player.x++;
        }
        if (current == 'q') {
            exit(0); // Quit game
        }
    }
}

void logic() {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i].alive && aliens[i].y == player.y - 1 && aliens[i].x == player.x) {
            gameOver();
        }
        // Move the aliens down
        if (aliens[i].alive) {
            aliens[i].y++;
            if (aliens[i].y >= HEIGHT) {
                gameOver();
            }
        }
    }

    // Check for alien collision with ground
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i].alive && aliens[i].y >= HEIGHT) {
            aliens[i].alive = 0; // Alien destroyed, change to dead state
        }
    }
}

void gameOver() {
    printf("\n\nGame Over! Your mission has failed!\n");
    exit(0);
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

    if (tcgetattr(0, &old) < 0)
        perror ("tcsetattr()");
    old.c_lflag &= ~ICANON;
    old.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &old);
    if (read(0, &buf, 1) < 0)
        perror ("read()");
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;
    tcsetattr(0, TCSADRAIN, &old);
    return (buf);
}