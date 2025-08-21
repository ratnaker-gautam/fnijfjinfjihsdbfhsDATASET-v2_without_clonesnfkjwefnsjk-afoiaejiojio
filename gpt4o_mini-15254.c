//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ALIENS 5

typedef struct {
    int x, y;
} Alien;

typedef struct {
    int x, y;
    int isAlive;
} Player;

void initAliens(Alien aliens[]) {
    for(int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = i * 7 + 1;
        aliens[i].y = 1;
    }
}

void initPlayer(Player *player) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;
    player->isAlive = 1;
}

void draw(Player player, Alien aliens[], int score) {
    system("clear");
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            if (y == player.y && x == player.x) {
                printf("P");
            } else {
                int alienFound = 0;
                for(int i = 0; i < NUM_ALIENS; i++) {
                    if (aliens[i].x == x && aliens[i].y == y) {
                        printf("A");
                        alienFound = 1;
                    }
                }
                if (!alienFound) {
                    printf(".");
                }
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int head = 0;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt; 
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    if ((read(STDIN_FILENO, &ch, 1)) == 1) {
        head = ch;
    }
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    return head;
}

void updateAliens(Alien aliens[]) {
    for(int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].y < HEIGHT - 1) {
            aliens[i].y++;
        }
    }
}

int main() {
    Alien aliens[NUM_ALIENS];
    Player player;
    int score = 0;
    initAliens(aliens);
    initPlayer(&player);
    
    while (player.isAlive) {
        draw(player, aliens, score);
        usleep(100000); // Sleep for 0.1 second

        if (kbhit()) {
            char c = getchar();
            if (c == 'a' && player.x > 0) {
                player.x--;
            } else if (c == 'd' && player.x < WIDTH - 1) {
                player.x++;
            } else if (c == ' ') {
                for (int i = 0; i < NUM_ALIENS; i++) {
                    if (aliens[i].x == player.x && aliens[i].y == 1) {
                        aliens[i].y = HEIGHT; // "Destroy" the alien
                        score++;
                    }
                }
            }
        }
        
        updateAliens(aliens);
        
        // Check for collisions
        for (int i = 0; i < NUM_ALIENS; i++) {
            if (aliens[i].y == player.y) {
                player.isAlive = 0; // Player hit by an alien
            }
        }
    }
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}