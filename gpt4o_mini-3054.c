//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ALIENS 5

typedef struct {
    int x, y;
} Alien;

typedef struct {
    int x, y;
} Player;

void init_game(Player *player, Alien aliens[], int num_aliens) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;
    for (int i = 0; i < num_aliens; ++i) {
        aliens[i].x = (i * (WIDTH / num_aliens)) + 1;
        aliens[i].y = 1;
    }
}

void draw(Player *player, Alien aliens[], int num_aliens) {
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < WIDTH + 2; ++i) printf("#");
    printf("\n");

    for (int y = 0; y < HEIGHT; ++y) {
        printf("#");
        for (int x = 0; x < WIDTH; ++x) {
            int printed = 0;
            if (y == player->y && x == player->x) {
                printf("A"); // Draw player
                printed = 1;
            }
            for (int i = 0; i < num_aliens; ++i) {
                if (y == aliens[i].y && x == aliens[i].x) {
                    printf("V"); // Draw aliens
                    printed = 1;
                }
            }
            if (!printed) printf(" ");
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; ++i) printf("#");
    printf("\n");
    fflush(stdout);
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

void game_loop() {
    Player player;
    Alien aliens[NUM_ALIENS];
    int game_running = 1;

    init_game(&player, aliens, NUM_ALIENS);

    while(game_running) {
        draw(&player, aliens, NUM_ALIENS);

        if (kbhit()) {
            char input = getchar();
            if (input == 'a' && player.x > 0) player.x--; // Move left
            else if (input == 'd' && player.x < WIDTH - 1) player.x++; // Move right
            else if (input == 'q') game_running = 0; // Quit
        }
        usleep(100000); // Sleep for 100ms
    }
}

int main() {
    game_loop();
    printf("Game Over!\n");
    return 0;
}