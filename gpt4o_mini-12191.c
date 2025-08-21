//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 15
#define MAX_ALIENS 10

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Alien;

typedef struct {
    Position pos;
    int alive;
} Player;

void setup(Player* player, Alien aliens[], int* alien_count) {
    player->pos.x = WIDTH / 2;
    player->pos.y = HEIGHT - 1;
    player->alive = 1;

    *alien_count = 0;
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (i % (MAX_ALIENS / 3) == 0) {
            aliens[*alien_count].pos.x = (i * 2) % WIDTH;
            aliens[*alien_count].pos.y = i / (MAX_ALIENS / 3);
            aliens[*alien_count].alive = 1;
            (*alien_count)++;
        }
    }
}

void draw(Player* player, Alien aliens[], int alien_count) {
    system("clear");  // Linux command to clear the screen

    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            if (x == player->pos.x && y == player->pos.y) {
                printf("P");  
            } else {
                int is_alien = 0;
                for (int a = 0; a < alien_count; a++) {
                    if (aliens[a].alive && aliens[a].pos.x == x && aliens[a].pos.y == y) {
                        printf("A");
                        is_alien = 1;
                        break;
                    }
                }
                if (!is_alien) printf(" ");
            }
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");
}

int kbhit() {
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

    if(res < 0) return 0;
    else return 1;
}

int getch() {
    char ch;
    if(kbhit()) {
        read(STDIN_FILENO, &ch, 1);
        return ch;
    }
    return 0;
}

void update(Player* player, Alien aliens[], int alien_count, int direction) {
    if (direction == 1 && player->pos.x < WIDTH - 1) player->pos.x++;
    else if (direction == -1 && player->pos.x > 0) player->pos.x--;
    
    // Move aliens down
    for (int i = 0; i < alien_count; i++) {
        if (aliens[i].alive) {
            aliens[i].pos.y++;
            if (aliens[i].pos.y >= HEIGHT) {
                player->alive = 0;  // Player loses if aliens reach the bottom
            }
        }
    }
}

int main() {
    Player player;
    Alien aliens[MAX_ALIENS];
    int alien_count;
    int shot = 0;

    setup(&player, aliens, &alien_count);

    while (player.alive && alien_count > 0) {
        draw(&player, aliens, alien_count);
        int ch = getch();

        if (ch == 'a') {
            update(&player, aliens, alien_count, -1);
        } else if (ch == 'd') {
            update(&player, aliens, alien_count, 1);
        } else if (ch == ' ') {
            shot = 1;  // Player fires shot
        }

        if (shot) {
            for (int shot_y = HEIGHT - 2; shot_y >= 0; shot_y--) {
                for (int a = 0; a < alien_count; a++) {
                    if (aliens[a].alive && aliens[a].pos.y == shot_y && aliens[a].pos.x == player.pos.x) {
                        aliens[a].alive = 0;  // Hit an alien
                        shot = 0;  // Reset shot
                        break;
                    }
                }
            }
        }

        usleep(200000);  // Control the game speed
    }

    if (!player.alive) {
        printf("Game Over! Aliens invaded!\n");
    } else {
        printf("You have eliminated all aliens!\n");
    }

    return 0;
}