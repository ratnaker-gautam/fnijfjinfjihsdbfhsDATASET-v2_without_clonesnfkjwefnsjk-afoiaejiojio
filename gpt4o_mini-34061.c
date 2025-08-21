//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 30
#define HEIGHT 20
#define MAX_ENEMIES 12

char screen[HEIGHT][WIDTH];
int player_pos = WIDTH / 2;
int enemies[MAX_ENEMIES][2];
int enemy_count = 0;
int bullet_pos[WIDTH] = {-1};
int game_over = 0;

void setup_terminal() {
    struct termios new_settings;
    tcgetattr(0, &new_settings);
    new_settings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &new_settings);
}

void restore_terminal() {
    struct termios original_settings;
    tcgetattr(0, &original_settings);
    original_settings.c_lflag |= (ICANON | ECHO);
    tcsetattr(0, TCSANOW, &original_settings);
}

int kbhit() {
    struct termios oldt;
    struct termios newt;
    int ch;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    newt.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    
    return 0;
}

void initialize_enemies() {
    for(int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i][0] = i % (WIDTH - 1); // X position
        enemies[i][1] = i / (WIDTH - 1); // Y position (row)
    }
    enemy_count = MAX_ENEMIES;
}

void clear_screen() {
    printf("\x1b[H\x1b[J");
}

void draw() {
    clear_screen();
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            if (bullet_pos[x] == y) {
                printf("^");
            } else if (y == HEIGHT - 1 && x == player_pos) {
                printf("A");
            } else {
                int enemy_found = 0;
                for (int i = 0; i < enemy_count; i++) {
                    if (enemies[i][0] == x && enemies[i][1] == y) {
                        printf("M");
                        enemy_found = 1;
                        break;
                    }
                }
                if (!enemy_found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void move_bullet() {
    for (int x = 0; x < WIDTH; x++) {
        if (bullet_pos[x] != -1) {
            bullet_pos[x]--;
            if (bullet_pos[x] < 0) {
                bullet_pos[x] = -1;
            }
        }
    }
}

void shoot() {
    int shot_fired = 0;
    for (int x = 0; x < WIDTH; x++) {
        if (bullet_pos[x] == -1) {
            bullet_pos[x] = HEIGHT - 2;
            shot_fired = 1;
            break;
        }
    }
    if (!shot_fired) {
        printf("No bullets available!\n");
    }
}

void move_enemies() {
    for (int i = 0; i < enemy_count; i++) {
        if (enemies[i][1] >= HEIGHT - 1) {
            game_over = 1;
            return;
        }
        enemies[i][1]++;
    }
}

void update_game() {
    move_bullet();
    for (int i = 0; i < enemy_count; i++) {
        for (int x = 0; x < WIDTH; x++) {
            if (bullet_pos[x] == enemies[i][1] && x == enemies[i][0]) {
                bullet_pos[x] = -1;
                enemies[i][1] = HEIGHT; // remove enemy
                break;
            }
        }
    }
    move_enemies();
}

void terminate_game(int signum) {
    game_over = 1;
}

int main() {
    setup_terminal();
    signal(SIGINT, terminate_game);
    initialize_enemies();

    while (!game_over) {
        draw();
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && player_pos > 0) {
                player_pos--;
            } else if (ch == 'd' && player_pos < WIDTH - 1) {
                player_pos++;
            } else if (ch == ' ') {
                shoot();
            }
        }
        update_game();
        usleep(100000); // 0.1 second
    }

    restore_terminal();
    printf("Game Over!\n");
    return 0;
}