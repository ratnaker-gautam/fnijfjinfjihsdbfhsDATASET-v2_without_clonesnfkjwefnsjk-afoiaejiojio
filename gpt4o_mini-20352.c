//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ENEMIES 5
#define BULLET '*'
#define SPACESHIP '^'
#define ENEMY 'E'

char board[HEIGHT][WIDTH];
int spaceship_pos = WIDTH / 2;
int bullets[MAX_ENEMIES] = {0};
int enemies[MAX_ENEMIES] = {0};
int score = 0;

void init_game() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i] = rand() % (WIDTH - 1);
        bullets[i] = -1; // -1 means no bullet
    }
    board[HEIGHT - 1][spaceship_pos] = SPACESHIP;
}

void draw_board() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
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

void move_spaceship(int direction) {
    board[HEIGHT - 1][spaceship_pos] = ' ';
    spaceship_pos += direction;
    if (spaceship_pos < 0) spaceship_pos = 0;
    if (spaceship_pos >= WIDTH) spaceship_pos = WIDTH - 1;
    board[HEIGHT - 1][spaceship_pos] = SPACESHIP;
}

void shoot() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (bullets[i] == -1) {
            bullets[i] = HEIGHT - 2;
            break;
        }
    }
}

void update_bullets() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (bullets[i] >= 0) {
            board[bullets[i]][spaceship_pos] = ' ';
            bullets[i]--;
            if (bullets[i] < 0) {
                bullets[i] = -1;
            }
            else {
                board[bullets[i]][spaceship_pos] = BULLET;
            }
        }
    }
}

void update_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        int enemy_pos = HEIGHT / 2 + i; // Simple vertical movement
        if (enemy_pos < HEIGHT) {
            board[enemy_pos][enemies[i]] = ENEMY;
        }
        if (enemy_pos == HEIGHT - 1) {
            printf("Game Over! You lost!\n");
            exit(0);
        }
    }
}

void check_collisions() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (bullets[i] >= 0) {
            for (int j = 0; j < MAX_ENEMIES; j++) {
                if (bullets[i] == HEIGHT / 2 + j && bullets[i] != -1) {
                    bullets[i] = -1;
                    score += 10; // Increase score every time an enemy is shot down
                    enemies[j] = rand() % (WIDTH - 1);
                    break;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_game();
    while (1) {
        draw_board();
        update_bullets();
        update_enemies();
        check_collisions();
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') move_spaceship(-1);
            else if (ch == 'd') move_spaceship(1);
            else if (ch == ' ') shoot();
        }
        usleep(300000); // Control speed of the game
    }
    return 0;
}