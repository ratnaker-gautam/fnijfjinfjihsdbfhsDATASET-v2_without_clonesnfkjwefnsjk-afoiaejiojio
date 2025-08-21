//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FACES 1000
#define MAX_DICE 100

typedef struct {
    int num_faces;
    int faces[MAX_FACES];
} Die;

typedef struct {
    int num_dice;
    Die dice[MAX_DICE];
} Roll;

void init_die(Die *die) {
    int i;
    for (i = 0; i < MAX_FACES; i++) {
        die->faces[i] = i + 1;
    }
    die->num_faces = MAX_FACES;
}

void init_roll(Roll *roll) {
    int i;
    for (i = 0; i < MAX_DICE; i++) {
        init_die(&roll->dice[i]);
    }
    roll->num_dice = 1;
}

void roll_dice(Roll *roll) {
    int i, j, k;
    srand(time(NULL));
    for (i = 0; i < roll->num_dice; i++) {
        for (j = 0; j < roll->dice[i].num_faces; j++) {
            k = rand() % roll->dice[i].num_faces;
            roll->dice[i].faces[j] = roll->dice[i].faces[k];
            roll->dice[i].faces[k] = j + 1;
        }
    }
}

void print_roll(Roll *roll) {
    int i, j;
    for (i = 0; i < roll->num_dice; i++) {
        printf("Die %d: ", i + 1);
        for (j = 0; j < roll->dice[i].num_faces; j++) {
            printf("%d ", roll->dice[i].faces[j]);
        }
        printf("\n");
    }
}

int main() {
    Roll roll;
    init_roll(&roll);
    roll_dice(&roll);
    print_roll(&roll);
    return 0;
}