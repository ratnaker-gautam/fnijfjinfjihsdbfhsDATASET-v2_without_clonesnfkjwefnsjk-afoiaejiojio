//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 20
#define NUM_ALIENS 5

typedef struct {
    int x, y;
} Coordinate;

typedef struct {
    Coordinate position;
    int alive;
} Alien;

typedef struct {
    Coordinate position;
} Player;

void initializeAliens(Alien aliens[]) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].position.x = i * 5 + 1;
        aliens[i].position.y = 1;
        aliens[i].alive = 1;
    }
}

void draw(Player player, Alien aliens[]) {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            if (y == HEIGHT - 1 && x == player.position.x) {
                printf("A"); // Player representation
            } else {
                int alienFound = 0;
                for (int i = 0; i < NUM_ALIENS; i++) {
                    if (aliens[i].alive && aliens[i].position.x == x && aliens[i].position.y == y) {
                        printf("M"); // Alien representation
                        alienFound = 1;
                        break;
                    }
                }
                if (!alienFound)
                    printf(" ");
            }
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int oldflags;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int result = read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return (result == 1) ? ch : 0;
}

void updatePlayer(Player* player, char input) {
    if (input == 'a' && player->position.x > 0) {
        player->position.x--;
    } else if (input == 'd' && player->position.x < WIDTH - 1) {
        player->position.x++;
    }
}

int main() {
    Player player = {{WIDTH / 2, HEIGHT - 1}};
    Alien aliens[NUM_ALIENS];
    int running = 1;

    initializeAliens(aliens);

    while (running) {
        draw(player, aliens);
        char input = kbhit();
        
        if (input == 'q') {
            running = 0;
        }
        updatePlayer(&player, input);
        
        usleep(100000); // game loop delay
    }

    return 0;
}