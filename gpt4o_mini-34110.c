//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ALIENS 10

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int active;
} Alien;

void clear_screen() {
    printf("\033[H\033[J");
}

void draw(Player player, Alien aliens[], int alien_count) {
    clear_screen();
    for (int i = 0; i < WIDTH; i++) printf("-"); 
    printf("\n");
    
    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            if (j == HEIGHT - 1 && i == player.x)
                printf("^");
            else {
                int alien_found = 0;
                for (int k = 0; k < alien_count; k++) {
                    if (aliens[k].active && aliens[k].x == i && aliens[k].y == j) {
                        printf("A");
                        alien_found = 1;
                        break;
                    }
                }
                if (!alien_found) printf(" ");
            }
        }
        printf("\n");
    }
    
    for (int i = 0; i < WIDTH; i++) printf("-"); 
    printf("\n");
}

int kbhit(void) {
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

void update_aliens(Alien aliens[], int alien_count) {
    for (int i = 0; i < alien_count; i++) {
        if (aliens[i].active) {
            aliens[i].y++;
            if (aliens[i].y >= HEIGHT) {
                aliens[i].active = 0;  // Alien goes off screen
            }
        }
    }
}

void spawn_alien(Alien aliens[], int alien_count) {
    for (int i = 0; i < alien_count; i++) {
        if (!aliens[i].active) {
            aliens[i].x = rand() % WIDTH;
            aliens[i].y = 0;
            aliens[i].active = 1;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    Player player = {WIDTH / 2, HEIGHT - 1};
    Alien aliens[MAX_ALIENS] = {0};

    int score = 0;

    while (1) {
        draw(player, aliens, MAX_ALIENS);
        if (kbhit()) {
            char c = getchar();
            if (c == 'a' && player.x > 0) player.x--;     // Move left
            if (c == 'd' && player.x < WIDTH - 1) player.x++; // Move right
            if (c == 'q') break;                            // Quit
        }
        
        update_aliens(aliens, MAX_ALIENS);

        // Check collision with aliens
        for (int i = 0; i < MAX_ALIENS; i++) {
            if (aliens[i].active && aliens[i].y == HEIGHT - 1 && aliens[i].x == player.x) {
                printf("Game Over! Your score: %d\n", score);
                return 0;
            }
        }
        
        // Spawn an alien every 5 iterations
        static int frame_count = 0;
        if ((frame_count++ % 5) == 0) {
            spawn_alien(aliens, MAX_ALIENS);
        }

        usleep(200000); // Delay for game speed
    }

    return 0;
}