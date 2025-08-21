//Falcon2-11B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define MAX_ALIENS 100
#define MAX_NAMES 100
#define MAX_SCORES 100

typedef struct {
    char name[MAX_NAMES];
    int score;
} Player;

int main(int argc, char *argv[]) {
    int i, j, aliens[MAX_ALIENS];
    int scores[MAX_SCORES];
    char names[MAX_NAMES][MAX_NAMES];
    char input[MAX_NAMES];
    Player players[MAX_NAMES];
    srand(time(NULL));

    printf("Welcome to the C Alien Invasion Probability Calculator!\n");
    printf("Please enter your name:\n");
    fgets(input, MAX_NAMES, stdin);

    for (i = 0; i < MAX_NAMES; i++) {
        strcpy(names[i], input);
    }

    printf("Please enter the number of aliens:\n");
    scanf("%d", &j);

    for (i = 0; i < j; i++) {
        aliens[i] = rand() % MAX_ALIENS;
    }

    for (i = 0; i < j; i++) {
        scores[i] = rand() % MAX_SCORES;
    }

    printf("Alien Invasion Probability Calculator\n");
    printf("---------------------------------------\n");
    printf("Name:\t%s\n", names[0]);
    printf("Number of Aliens:\t%d\n", j);
    printf("Scores:\t%s\n", scores[0]);
    printf("---------------------------------------\n");
    printf("Alien #1:\n");
    printf("Score:\t%d\n", scores[0]);
    printf("Name:\t%s\n", names[aliens[0]]);
    printf("---------------------------------------\n");
    printf("Alien #2:\n");
    printf("Score:\t%d\n", scores[1]);
    printf("Name:\t%s\n", names[aliens[1]]);
    printf("---------------------------------------\n");
    printf("Alien #3:\n");
    printf("Score:\t%d\n", scores[2]);
    printf("Name:\t%s\n", names[aliens[2]]);
    printf("---------------------------------------\n");
    printf("Alien #4:\n");
    printf("Score:\t%d\n", scores[3]);
    printf("Name:\t%s\n", names[aliens[3]]);
    printf("---------------------------------------\n");
    printf("Alien #5:\n");
    printf("Score:\t%d\n", scores[4]);
    printf("Name:\t%s\n", names[aliens[4]]);
    printf("---------------------------------------\n");
    printf("Alien #6:\n");
    printf("Score:\t%d\n", scores[5]);
    printf("Name:\t%s\n", names[aliens[5]]);
    printf("---------------------------------------\n");
    printf("Alien #7:\n");
    printf("Score:\t%d\n", scores[6]);
    printf("Name:\t%s\n", names[aliens[6]]);
    printf("---------------------------------------\n");
    printf("Alien #8:\n");
    printf("Score:\t%d\n", scores[7]);
    printf("Name:\t%s\n", names[aliens[7]]);
    printf("---------------------------------------\n");
    printf("Alien #9:\n");
    printf("Score:\t%d\n", scores[8]);
    printf("Name:\t%s\n", names[aliens[8]]);
    printf("---------------------------------------\n");
    printf("Alien #10:\n");
    printf("Score:\t%d\n", scores[9]);
    printf("Name:\t%s\n", names[aliens[9]]);
    printf("---------------------------------------\n");

    return 0;
}