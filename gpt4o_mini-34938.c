//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ALIENS 5
#define ALIEN_LIMIT 3

typedef struct {
    int x, y;
    int alive;
} Alien;

typedef struct {
    int x, y;
} Player;

Alien aliens[MAX_ALIENS];
Player player;
int score = 0;
pthread_mutex_t lock;

void setup() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % WIDTH;
        aliens[i].y = rand() % (HEIGHT / 2);
        aliens[i].alive = 1;
    }
}

void draw() {
    system("clear"); // Use system call to clear terminal
    printf("Score: %d\n", score);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                printf("A");
            } else {
                int alien_present = 0;
                for (int k = 0; k < MAX_ALIENS; k++) {
                    if (aliens[k].alive && aliens[k].x == j && aliens[k].y == i) {
                        printf("V");
                        alien_present = 1;
                    }
                }
                if (!alien_present) {
                    printf(".");
                }
            }
        }
        printf("\n");
    }
}

void *alien_movement(void *arg) {
    while (1) {
        for (int i = 0; i < MAX_ALIENS; i++) {
            if (aliens[i].alive) {
                aliens[i].y++;
                if (aliens[i].y >= HEIGHT) {
                    aliens[i].alive = 0;
                }
            }
        }
        sleep(1);
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void *input_handler(void *arg) {
    while (1) {
        if (kbhit()) {
            char ch = getchar();
            pthread_mutex_lock(&lock);
            if (ch == 'a' && player.x > 0) {
                player.x--;
            } else if (ch == 'd' && player.x < WIDTH - 1) {
                player.x++;
            } else if (ch == ' ') {
                for (int i = 0; i < MAX_ALIENS; i++) {
                    if (aliens[i].alive && player.x == aliens[i].x && player.y == aliens[i].y) {
                        aliens[i].alive = 0;
                        score += 10;
                        break;
                    }
                }
            }
            pthread_mutex_unlock(&lock);
        }
        usleep(10000); // Sleep to prevent busy-waiting
    }
}

int main() {
    srand(time(NULL));
    setup();
    pthread_mutex_init(&lock, NULL);

    pthread_t alien_thread, input_thread;
    pthread_create(&alien_thread, NULL, alien_movement, NULL);
    pthread_create(&input_thread, NULL, input_handler, NULL);

    while (1) {
        pthread_mutex_lock(&lock);
        draw();
        pthread_mutex_unlock(&lock);
        usleep(500000); // Sleep for half a second
    }

    pthread_join(alien_thread, NULL);
    pthread_join(input_thread, NULL);
    pthread_mutex_destroy(&lock);
    return 0;
}