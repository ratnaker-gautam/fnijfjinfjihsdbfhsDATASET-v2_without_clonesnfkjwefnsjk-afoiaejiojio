//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: standalone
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
    int alive;
} alien_t;

typedef struct {
    int x, y;
} player_t;

void init_game(alien_t aliens[], player_t *player) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = rand() % WIDTH;
        aliens[i].y = rand() % (HEIGHT / 2); // Keep aliens at the top half
        aliens[i].alive = 1;
    }
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;
}

void draw(alien_t aliens[], player_t player) {
    system("clear"); // Clear console to redraw

    // Draw aliens
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].alive) {
            printf("\033[%d;%dH*", aliens[i].y + 1, aliens[i].x + 1);
        }
    }

    // Draw player
    printf("\033[%d;%dH^", player.y + 1, player.x + 1);

    // Move cursor to the bottom of the screen
    printf("\033[%d;1H", HEIGHT + 1);
    printf("Use A/D to move left/right. Press Q to quit.\n");
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int res;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    res = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if (res == 1) {
        return ch;
    }

    return 0;
}

void move_player(player_t *player, char direction) {
    if (direction == 'a' && player->x > 0) {
        player->x--;
    } else if (direction == 'd' && player->x < WIDTH - 1) {
        player->x++;
    }
}

void update_aliens(alien_t aliens[]) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].alive) {
            aliens[i].y++; // Move aliens down
            if (aliens[i].y >= HEIGHT) {
                // Alien reached the bottom
                printf("\nGame Over! Some aliens made it!\n");
                exit(0);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    alien_t aliens[NUM_ALIENS];
    player_t player;
    char input;

    init_game(aliens, &player);

    while (1) {
        draw(aliens, player);
        update_aliens(aliens);

        input = kbhit();
        if (input == 'q') {
            break;
        } else if (input) {
            move_player(&player, input);
        }

        usleep(100000); // Sleep for a short while
    }

    printf("Thanks for playing!\n");
    return 0;
}