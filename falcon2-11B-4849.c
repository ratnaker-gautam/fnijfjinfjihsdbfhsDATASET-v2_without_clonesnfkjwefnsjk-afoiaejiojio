//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int num_rooms = 10;
    int num_monsters = 5;
    int num_spiders = 2;
    int num_zombies = 3;
    int num_ghosts = 1;
    int num_skeletons = 1;
    int num_witches = 1;

    int room_num = 1;
    int monster_num = 1;
    int spider_num = 1;
    int zombie_num = 1;
    int ghost_num = 1;
    int skeleton_num = 1;
    int witch_num = 1;

    srand(time(0));

    while (room_num <= num_rooms) {
        if (rand() % 2 == 0) {
            printf("You enter a dark and spooky room with a strange aura.\n");
        } else {
            printf("You enter a cozy room with a warm fireplace and comfortable chairs.\n");
        }

        printf("There is a %d%% chance that you will encounter a monster in this room.\n", 100 - rand() % 100);
        printf("There is a %d%% chance that you will encounter a spider in this room.\n", 100 - rand() % 100);
        printf("There is a %d%% chance that you will encounter a zombie in this room.\n", 100 - rand() % 100);
        printf("There is a %d%% chance that you will encounter a ghost in this room.\n", 100 - rand() % 100);
        printf("There is a %d%% chance that you will encounter a skeleton in this room.\n", 100 - rand() % 100);
        printf("There is a %d%% chance that you will encounter a witch in this room.\n", 100 - rand() % 100);

        if (rand() % 100 < 50) {
            printf("You encounter a %d monster in this room!\n", monster_num);
            monster_num++;
        }

        if (rand() % 100 < 50) {
            printf("You encounter a %d spider in this room!\n", spider_num);
            spider_num++;
        }

        if (rand() % 100 < 50) {
            printf("You encounter a %d zombie in this room!\n", zombie_num);
            zombie_num++;
        }

        if (rand() % 100 < 50) {
            printf("You encounter a %d ghost in this room!\n", ghost_num);
            ghost_num++;
        }

        if (rand() % 100 < 50) {
            printf("You encounter a %d skeleton in this room!\n", skeleton_num);
            skeleton_num++;
        }

        if (rand() % 100 < 50) {
            printf("You encounter a %d witch in this room!\n", witch_num);
            witch_num++;
        }

        room_num++;
    }

    printf("You escaped the haunted house!\n");

    return 0;
}