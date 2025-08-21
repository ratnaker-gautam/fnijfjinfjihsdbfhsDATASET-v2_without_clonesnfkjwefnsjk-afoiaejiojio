//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>

#define HEIGHT 20
#define WIDTH 40
#define TOTAL_ENEMIES 5
#define SHOTS 10

char board[HEIGHT][WIDTH];
int enemy_positions[TOTAL_ENEMIES];
int player_position = WIDTH / 2;
int player_lives = 3;
int score = 0;

void init_board() {
    memset(board, ' ', sizeof(board));
    for (int i = 0; i < WIDTH; i++) {
        board[HEIGHT - 1][i] = '-';
    }
}

void draw_board() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(board[i][j]);
        }
        putchar('\n');
    }
    printf("Score: %d | Lives: %d\n", score, player_lives);
}

void place_enemies() {
    for (int i = 0; i < TOTAL_ENEMIES; i++) {
        enemy_positions[i] = rand() % (WIDTH - 2) + 1; // Leave borders
        board[i][enemy_positions[i]] = 'E';
    }
}

void move_enemies() {
    for (int i = 0; i < TOTAL_ENEMIES; i++) {
        if (board[i][enemy_positions[i]] == 'E') {
            board[i][enemy_positions[i]] = ' ';
            enemy_positions[i] = (enemy_positions[i] + 1) % (WIDTH - 2) + 1; // wrap around
            board[i][enemy_positions[i]] = 'E';
        }
    }
}

int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void player_move(int direction) {
    if (direction == -1 && player_position > 1) {
        board[HEIGHT - 2][player_position] = ' ';
        player_position--;
    } else if (direction == 1 && player_position < WIDTH - 2) {
        board[HEIGHT - 2][player_position] = ' ';
        player_position++;
    }
    board[HEIGHT - 2][player_position] = 'P';
}

void shoot(int shot_positions[]) {
    for (int i = 0; i < SHOTS; i++) {
        if (shot_positions[i] > 0) {
            if (shot_positions[i] > 0) {
                board[shot_positions[i]][player_position] = ' ';
                shot_positions[i]--;
                if (shot_positions[i] < HEIGHT - 1) {
                    if (board[shot_positions[i]][enemy_positions[i]] == 'E') {
                        score += 100;
                        enemy_positions[i] = -1; // Mark as "dead"
                        board[shot_positions[i]][player_position] = ' ';
                    } else {
                        board[shot_positions[i]][player_position] = '|';
                    }
                }
            }
        }
    }
}

void check_collisions() {
    for (int i = 0; i < TOTAL_ENEMIES; i++) {
        if (enemy_positions[i] == player_position && enemy_positions[i] != -1) {
            player_lives--;
            enemy_positions[i] = -1; // Marking enemy as defeated
            if (player_lives <= 0) {
                printf("Game Over! Final Score: %d\n", score);
                exit(0);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    place_enemies();
    board[HEIGHT - 2][player_position] = 'P';

    int shot_positions[SHOTS] = {0};
    while (1) {
        draw_board();
        char input = getch();
        
        if (input == 'a') player_move(-1);
        else if (input == 'd') player_move(1);
        else if (input == ' ') {
            for (int i = 0; i < SHOTS; i++) {
                if (shot_positions[i] == 0) {
                    shot_positions[i] = HEIGHT - 2;
                    break;
                }
            }
        }

        move_enemies();
        shoot(shot_positions);
        check_collisions();
    }
    
    return 0;
}