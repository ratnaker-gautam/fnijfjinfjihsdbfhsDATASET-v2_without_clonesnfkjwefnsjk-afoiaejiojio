//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PIXEL_CHAR '#'
#define EMPTY_CHAR ' '
#define NUM_PLAYERS 2

typedef struct {
    int player_id;
    int x;
    int y;
    char avatar;
} Player;

char canvas[HEIGHT][WIDTH];
Player players[NUM_PLAYERS];

void initialize_game() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = EMPTY_CHAR;
        }
    }

    players[0].player_id = 0;
    players[0].x = 1;
    players[0].y = 1;
    players[0].avatar = 'A';

    players[1].player_id = 1;
    players[1].x = 2;
    players[1].y = 2;
    players[1].avatar = 'B';
}

void render_canvas() {
    printf("\033[H\033[J"); // Clear the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int is_player = 0;
            for (int k = 0; k < NUM_PLAYERS; k++) {
                if (players[k].x == j && players[k].y == i) {
                    putchar(players[k].avatar);
                    is_player = 1;
                    break;
                }
            }
            if (!is_player) {
                putchar(canvas[i][j]);
            }
        }
        putchar('\n');
    }
}

void* player_input(void* arg) {
    Player* player = (Player*)arg;
    while (1) {
        char input;
        read(STDIN_FILENO, &input, 1);
        int old_x = player->x;
        int old_y = player->y;

        switch (input) {
            case 'w':
                if (player->y > 0) player->y--;
                break;
            case 's':
                if (player->y < HEIGHT - 1) player->y++;
                break;
            case 'a':
                if (player->x > 0) player->x--;
                break;
            case 'd':
                if (player->x < WIDTH - 1) player->x++;
                break;
            default:
                break;
        }

        // Clear old position
        if (old_x != player->x || old_y != player->y) {
            canvas[old_y][old_x] = EMPTY_CHAR; // Clear old position
        }
    }
    return NULL;
}

int kbhit(void) {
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

int main() {
    pthread_t threads[NUM_PLAYERS];

    initialize_game();

    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, player_input, &players[i]);
    }

    while (1) {
        render_canvas();
        usleep(100000); // Sleep for 100ms
    }

    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}