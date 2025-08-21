//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAP_WIDTH 28
#define MAP_HEIGHT 31
#define PACMAN_X 14
#define PACMAN_Y 23

char map[MAP_HEIGHT][MAP_WIDTH] = {
    "##############################",
    "#                            #",
    "#        ####################  #",
    "#        #                  #  #",
    "#        #                  #  #",
    "#        ####################  #",
    "#                            #",
    "#       ######################",
    "#       #                    #",
    "#       #                    #",
    "#       ######################",
    "#                            #",
    "#  ############################",
    "#  #                        #  #",
    "#  #                        #  #",
    "#  ############################",
    "#                            #",
    "#       ######################",
    "#       #                    #",
    "#       #                    #",
    "#       ######################",
    "#                            #",
    "#  ############################",
    "#  #                        #  #",
    "#  #                        #  #",
    "#  ############################",
    "#                            #",
    "#        ####################  #",
    "#        #                  #  #",
    "#        #                  #  #",
    "#        ####################  #",
    "#                            #",
    "##############################"
};

int pacman_x = PACMAN_X;
int pacman_y = PACMAN_Y;
int score = 0;

pthread_mutex_t lock;

void* move_pacman(void* arg) {
    int direction = (int)arg;

    while (1) {
        pthread_mutex_lock(&lock);

        switch (direction) {
            case 0:
                if (map[pacman_y - 1][pacman_x] != '#') {
                    pacman_y--;
                }
                break;
            case 1:
                if (map[pacman_y][pacman_x + 1] != '#') {
                    pacman_x++;
                }
                break;
            case 2:
                if (map[pacman_y + 1][pacman_x] != '#') {
                    pacman_y++;
                }
                break;
            case 3:
                if (map[pacman_y][pacman_x - 1] != '#') {
                    pacman_x--;
                }
                break;
        }

        if (map[pacman_y][pacman_x] == '.') {
            score++;
            map[pacman_y][pacman_x] = ' ';
        }

        pthread_mutex_unlock(&lock);

        usleep(100000);
    }

    return NULL;
}

void* update_display(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);

        system("clear");

        for (int i = 0; i < MAP_HEIGHT; i++) {
            for (int j = 0; j < MAP_WIDTH; j++) {
                if (i == pacman_y && j == pacman_x) {
                    printf("P");
                } else {
                    printf("%c", map[i][j]);
                }
            }
            printf("\n");
        }

        printf("Score: %d\n", score);

        pthread_mutex_unlock(&lock);

        usleep(100000);
    }

    return NULL;
}

int main() {
    pthread_t pacman_thread, display_thread;

    pthread_mutex_init(&lock, NULL);

    pthread_create(&pacman_thread, NULL, move_pacman, (void*)0);
    pthread_create(&display_thread, NULL, update_display, NULL);

    pthread_join(pacman_thread, NULL);
    pthread_join(display_thread, NULL);

    pthread_mutex_destroy(&lock);

    return 0;
}