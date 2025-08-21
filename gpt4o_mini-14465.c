//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define BOARD_WIDTH 20
#define BOARD_HEIGHT 10
#define NUM_INVADERS 5

char board[BOARD_HEIGHT][BOARD_WIDTH];
int player_pos = BOARD_WIDTH / 2;
int invaders[NUM_INVADERS];
int game_over = 0;
pthread_mutex_t board_mutex;

void initialize_board() {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            board[i][j] = ' ';
        }
    }
    for (int i = 0; i < NUM_INVADERS; i++) {
        invaders[i] = i + 1; // Simple vertical positioning
    }
}

void render_board() {
    pthread_mutex_lock(&board_mutex);
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (i == BOARD_HEIGHT - 1 && j == player_pos) {
                printf("A"); // Player spaceship
            } else if (i < NUM_INVADERS && invaders[i] > 0) {
                printf("V"); // Invader
            } else {
                printf("%c", board[i][j]);
            }
        }
        printf("\n");
    }
    pthread_mutex_unlock(&board_mutex);
}

int kbhit() {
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
        return 1; // Key hit
    }
    return 0; // No key hit
}

void *invader_movement(void *arg) {
    while (!game_over) {
        for (int i = 0; i < NUM_INVADERS; i++) {
            if (invaders[i] > 0) {
                invaders[i]++; // Move invaders down
                if (invaders[i] >= BOARD_HEIGHT) {
                    game_over = 1; // Game over if they reach the bottom
                }
            }
        }
        sleep(1);
    }
    return NULL;
}

void process_input() {
    while (!game_over) {
        if (kbhit()) {
            char c = getchar();
            if (c == 'a' && player_pos > 0) {
                player_pos--; // Move left
            } else if (c == 'd' && player_pos < BOARD_WIDTH - 1) {
                player_pos++; // Move right
            } else if (c == ' ') { // Fire
                for (int i = 0; i < NUM_INVADERS; i++) {
                    if (invaders[i] == BOARD_HEIGHT - 1) {
                        invaders[i] = 0; // Hit invader
                    }
                }
            }
        }
    }
}

int main() {
    pthread_t invader_thread;
    pthread_mutex_init(&board_mutex, NULL);
    
    initialize_board();
    
    pthread_create(&invader_thread, NULL, invader_movement, NULL);
    
    while (!game_over) {
        render_board();
        process_input();
        usleep(100000); // Add a small delay to reduce CPU usage
    }
    
    pthread_join(invader_thread, NULL);
    
    printf("Game Over!\n");
    pthread_mutex_destroy(&board_mutex);
    return 0;
}