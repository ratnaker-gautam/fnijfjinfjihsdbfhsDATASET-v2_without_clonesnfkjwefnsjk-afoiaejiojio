//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int room_num;
    int personality;
    int is_active;
} Ghost;

Ghost ghouls[MAX_GHOULS] = {
    {"Mr. Bartholomew", 1, 3, 1},
    {"Ms. Abigail", 3, 2, 1},
    {"The Disembodied", 2, 1, 1},
    {"Mr. Edgar", 4, 4, 1},
    {"The Phantom", 5, 3, 0}
};

void move_ghosts() {
    for (int i = 0; i < MAX_GHOULS; i++) {
        if (ghouls[i].is_active) {
            switch (ghouls[i].personality) {
                case 1:
                    ghouls[i].room_num = rand() % 5 + 1;
                    break;
                case 2:
                    ghouls[i].room_num = (ghouls[i].room_num - 1) % 5 + 1;
                    break;
                case 3:
                    ghouls[i].room_num = (ghouls[i].room_num + 1) % 5 + 1;
                    break;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    move_ghosts();

    for (int i = 0; i < MAX_GHOULS; i++) {
        printf("Ghost: %s, Room: %d\n", ghouls[i].name, ghouls[i].room_num);
    }

    return 0;
}