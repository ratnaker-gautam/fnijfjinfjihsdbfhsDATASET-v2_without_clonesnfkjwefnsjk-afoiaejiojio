//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define ALIEN_ROWS 3
#define ALIEN_COLS 8
#define PLAYER_SYMBOL 'A'
#define ALIEN_SYMBOL 'V'
#define BULLET_SYMBOL '|'

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x[ALIEN_ROWS][ALIEN_COLS];
    int y[ALIEN_ROWS][ALIEN_COLS];
} Aliens;

typedef struct {
    int x, y;
    int active;
} Bullet;

void init_game(Player *player, Aliens *aliens, Bullet *bullet) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;
    
    for (int i = 0; i < ALIEN_ROWS; i++) {
        for (int j = 0; j < ALIEN_COLS; j++) {
            aliens->x[i][j] = j * 3 + 1; // position aliens with spacing
            aliens->y[i][j] = i + 1; // align aliens in rows
        }
    }

    bullet->active = 0; // bullet not active initially
}

void draw_game(Player player, Aliens aliens, Bullet bullet) {
    system("clear"); // clear the screen
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("%c", PLAYER_SYMBOL);
            } else if (bullet.active && i == bullet.y && j == bullet.x) {
                printf("%c", BULLET_SYMBOL);
            } else {
                int alien_found = 0;
                for (int a = 0; a < ALIEN_ROWS; a++) {
                    for (int b = 0; b < ALIEN_COLS; b++) {
                        if (i == aliens.y[a][b] && j == aliens.x[a][b]) {
                            printf("%c", ALIEN_SYMBOL);
                            alien_found = 1;
                        }
                    }
                }
                if (!alien_found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void update_bullet(Bullet *bullet, Aliens *aliens) {
    if (bullet->active) {
        bullet->y--; // move bullet up
        
        // Check for collision with aliens
        for (int i = 0; i < ALIEN_ROWS; i++) {
            for (int j = 0; j < ALIEN_COLS; j++) {
                if (aliens->x[i][j] > 0 && bullet->x == aliens->x[i][j] && bullet->y == aliens->y[i][j]) {
                    aliens->x[i][j] = -1; // mark alien as destroyed
                    bullet->active = 0;    // deactivate bullet
                }
            }
        }
        
        if (bullet->y < 0) {
            bullet->active = 0; // deactivate if out of bounds
        }
    }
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
    Player player;
    Aliens aliens;
    Bullet bullet;
    char press;

    init_game(&player, &aliens, &bullet);

    while (1) {
        draw_game(player, aliens, bullet);
        update_bullet(&bullet, &aliens);

        if (kbhit()) {
            press = getchar();
            if (press == 'a' && player.x > 0) player.x--; // move left
            if (press == 'd' && player.x < WIDTH - 1) player.x++; // move right
            if (press == ' ') {
                if (!bullet.active) { // fire bullet
                    bullet.x = player.x;
                    bullet.y = player.y - 1;
                    bullet.active = 1;
                }
            }
        }

        usleep(100000); // control game speed
    }

    return 0;
}