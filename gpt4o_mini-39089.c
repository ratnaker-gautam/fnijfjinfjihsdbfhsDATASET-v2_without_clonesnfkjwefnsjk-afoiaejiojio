//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_CHANCE 5
#define PLAYER_LIVES 3

typedef struct {
    int x, y;
    int alive;
} Player;

typedef struct {
    int x, y;
    int alive;
} Alien;

Player players[2];
Alien aliens[20];
int alien_count = 0, score[2] = {0}, alive_aliens = 0;

void init_game() {
    players[0] = (Player){WIDTH / 4, HEIGHT - 1, 1}; // Player 1
    players[1] = (Player){3 * WIDTH / 4, HEIGHT - 1, 1}; // Player 2

    alien_count = 0;
    alive_aliens = 0;
    score[0] = score[1] = 0;

    for (int i = 0; i < 20; i++) {
        aliens[i] = (Alien){-1, -1, 0}; // Initialize aliens
    }
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int print_char = ' ';
            if (y == players[0].y && x == players[0].x) {
                print_char = 'A'; // Player 1
            }
            if (y == players[1].y && x == players[1].x) {
                print_char = 'B'; // Player 2
            }
            for (int a = 0; a < alien_count; a++) {
                if (aliens[a].alive && aliens[a].x == x && aliens[a].y == y) {
                    print_char = 'X'; // Alien
                }
            }
            printf("%c", print_char);
        }
        printf("\n");
    }
    printf("Score P1: %d  Score P2: %d\n", score[0], score[1]);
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

void spawn_alien() {
    if (alien_count < 20 && rand() % ALIEN_CHANCE == 0) {
        aliens[alien_count] = (Alien){rand() % (WIDTH - 1), 0, 1};
        alien_count++;
    }
}

void move_aliens() {
    for (int i = 0; i < alien_count; i++) {
        if (aliens[i].alive) {
            aliens[i].y++;
            if (aliens[i].y >= HEIGHT) {
                players[0].alive = players[1].alive = 0; // Game over if an alien reaches the bottom
            }
        }
    }
}

void shoot(int player_index) {
    for (int i = 0; i < alien_count; i++) {
        if (aliens[i].alive && aliens[i].x == players[player_index].x) {
            aliens[i].alive = 0;
            score[player_index]++;
        }
    }
}

int main() {
    srand(time(NULL));
    init_game();
    int player_input;

    while (players[0].alive && players[1].alive) {
        draw();
        spawn_alien();
        move_aliens();

        if (kbhit()) {
            player_input = getchar();
            if (player_input == 'a') players[0].x = (players[0].x > 0) ? players[0].x - 1 : 0; // Move left Player 1
            if (player_input == 'd') players[0].x = (players[0].x < WIDTH-1) ? players[0].x + 1 : WIDTH-1; // Move right Player 1
            if (player_input == ' ') shoot(0); // Shoot Player 1

            if (player_input == 'j') players[1].x = (players[1].x > 0) ? players[1].x - 1 : 0; // Move left Player 2
            if (player_input == 'l') players[1].x = (players[1].x < WIDTH-1) ? players[1].x + 1 : WIDTH-1; // Move right Player 2
            if (player_input == 'k') shoot(1); // Shoot Player 2
        }

        usleep(100000); // Control the game speed
    }

    printf("Game Over!\n");
    return 0;
}