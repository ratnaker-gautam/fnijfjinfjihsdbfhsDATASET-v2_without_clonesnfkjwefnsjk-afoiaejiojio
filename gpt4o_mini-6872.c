//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_LIMIT 5

char field[HEIGHT][WIDTH];
int player1_pos, player2_pos;
int alien_positions[ALIEN_LIMIT];
int alien_count = ALIEN_LIMIT;

void init_game() {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            field[i][j] = ' ';
    
    player1_pos = WIDTH / 4;
    player2_pos = 3 * WIDTH / 4;

    for (int i = 0; i < alien_count; i++) {
        alien_positions[i] = rand() % (WIDTH - 2) + 1;
    }
}

void draw() {
    // Clear screen
    printf("\033[H\033[J");
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == player1_pos) {
                printf("A"); // Player 1
            } else if (i == HEIGHT - 1 && j == player2_pos) {
                printf("B"); // Player 2
            } else {
                int is_alien = 0;
                for (int k = 0; k < alien_count; k++) {
                    if (i == 0 && j == alien_positions[k]) {
                        printf("M"); // Aliens
                        is_alien = 1;
                        break;
                    }
                }
                if (!is_alien) {
                    printf("%c", field[i][j]);
                }
            }
        }
        printf("\n");
    }
}

void move_player(int *player_pos, int direction) {
    if (*player_pos + direction >= 0 && *player_pos + direction < WIDTH) {
        *player_pos += direction;
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update_alien_positions() {
    for (int i = 0; i < alien_count; i++) {
        alien_positions[i] = (alien_positions[i] + (rand() % 3 - 1)) % WIDTH;
    }
}

void game_over() {
    printf("Game Over!\n");
    exit(0);
}

int main() {
    srand(time(NULL));
    init_game();
    
    while (1) {
        draw();
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') move_player(&player1_pos, -1);
            if (ch == 'd') move_player(&player1_pos, 1);
            if (ch == 'j') move_player(&player2_pos, -1);
            if (ch == 'l') move_player(&player2_pos, 1);
            if (ch == 'q') game_over(); // Quit the game
        }
        update_alien_positions();
        usleep(100000); // Control game speed
    }

    return 0;
}