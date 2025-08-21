//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define SCREEN_WIDTH 40
#define SCREEN_HEIGHT 20
#define MAX_ENEMIES 10

typedef struct {
    int x, y;
    int active;
} Enemy;

typedef struct {
    int x, y;
    char symbol;
} Player;

void clear_screen() {
    printf("\033[H\033[J");
}

void setup_terminal() {
    struct termios new_settings;
    tcgetattr(0, &new_settings);
    new_settings.c_lflag &= ~ICANON;
    new_settings.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &new_settings);
}

void reset_terminal() {
    struct termios new_settings;
    tcgetattr(0, &new_settings);
    new_settings.c_lflag |= ICANON;
    new_settings.c_lflag |= ECHO;
    tcsetattr(0, TCSANOW, &new_settings);
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldfildes;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    newt.c_lflag &= ~ECHO;
    tcsetattr(0, TCSANOW, &newt);
    oldfildes = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldfildes | O_NONBLOCK);

    ch = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldfildes);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void draw_screen(Player player, Enemy enemies[], int enemy_count) {
    clear_screen();
    
    // Draw player
    for(int i = 0; i < SCREEN_HEIGHT; i++) {
        for(int j = 0; j < SCREEN_WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("%c", player.symbol);
            } else {
                int is_enemy = 0;
                for(int k = 0; k < enemy_count; k++) {
                    if (enemies[k].active && enemies[k].y == i && enemies[k].x == j) {
                        printf("X");
                        is_enemy = 1;
                        break;
                    }
                }
                if (!is_enemy) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void update_enemies(Enemy enemies[], int enemy_count) {
    for(int i = 0; i < enemy_count; i++) {
        if (enemies[i].active) {
            enemies[i].y++;
            if (enemies[i].y >= SCREEN_HEIGHT) {
                enemies[i].active = 0; // Deactivate enemy if it goes off screen
            }
        }
    }
}

void spawn_enemies(Enemy enemies[], int enemy_count) {
    srand(time(NULL));
    for(int i = 0; i < enemy_count; i++) {
        enemies[i].x = rand() % SCREEN_WIDTH;
        enemies[i].y = 0; // Start from the top
        enemies[i].active = 1; // Set the enemy to be active
    }
}

int main() {
    setup_terminal();
    
    Player player = {SCREEN_WIDTH / 2, SCREEN_HEIGHT - 1, '^'};
    Enemy enemies[MAX_ENEMIES];
    
    spawn_enemies(enemies, MAX_ENEMIES);
    
    while (1) {
        draw_screen(player, enemies, MAX_ENEMIES);
        
        if (kbhit()) {
            char c = getchar();
            if (c == 'a' && player.x > 0) player.x--;
            if (c == 'd' && player.x < SCREEN_WIDTH - 1) player.x++;
            if (c == 'q') break; // Quit on 'q'
        }

        update_enemies(enemies, MAX_ENEMIES);
        usleep(200000); // delay for game speed
    }

    reset_terminal();
    return 0;
}