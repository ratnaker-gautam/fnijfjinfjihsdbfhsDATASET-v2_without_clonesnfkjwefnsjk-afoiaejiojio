//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KNIGHTS 100
#define MAX_TOURNAMENTS 10

typedef struct {
    char name[50];
    int skill;
} Knight;

Knight knights[MAX_KNIGHTS];
int num_knights = 0;

void add_knight(char* name, int skill) {
    if (num_knights >= MAX_KNIGHTS) {
        printf("Error: Too many knights!\n");
        return;
    }

    strcpy(knights[num_knights].name, name);
    knights[num_knights].skill = skill;
    num_knights++;
}

void joust_tournament(int num_rounds) {
    int i, j, winner;
    for (i = 0; i < num_rounds; i++) {
        printf("Round %d:\n", i+1);
        for (j = 0; j < num_knights/2; j++) {
            winner = rand() % 2;
            if (winner == 0) {
                printf("%s defeats %s!\n", knights[j*2].name, knights[(j*2)+1].name);
            } else {
                printf("%s defeats %s!\n", knights[(j*2)+1].name, knights[j*2].name);
            }
        }
        num_knights /= 2;
    }

    printf("And the champion is... %s!\n", knights[0].name);
}

void main() {
    srand(time(0));

    add_knight("Sir Lancelot", 9);
    add_knight("Sir Galahad", 8);
    add_knight("Sir Percival", 7);
    add_knight("Sir Gawain", 6);
    add_knight("Sir Tristan", 5);

    joust_tournament(MAX_TOURNAMENTS);
}