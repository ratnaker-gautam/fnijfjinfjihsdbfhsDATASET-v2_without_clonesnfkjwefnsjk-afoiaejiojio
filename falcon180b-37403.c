//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_CONSPIRACIES 100
#define MAX_WORDS 1000

typedef struct {
    char name[20];
    int money;
    int score;
} Player;

typedef struct {
    char theory[100];
    int probability;
} Conspiracy;

Player players[MAX_PLAYERS];
Conspiracy conspiracies[MAX_CONSPIRACIES];
char words[MAX_WORDS];

void initialize() {
    srand(time(NULL));
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "Player ");
        sprintf(&players[i].name[7], "%d", i + 1);
        players[i].money = 1000;
        players[i].score = 0;
    }
    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        conspiracies[i].theory[0] = '\0';
        conspiracies[i].probability = 0;
    }
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i] = '\0';
    }
}

void generateConspiracies() {
    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        char theory[100];
        sprintf(theory, "The %s is a hoax perpetrated by the government to control our minds.", words[rand() % MAX_WORDS]);
        strcpy(conspiracies[i].theory, theory);
        conspiracies[i].probability = rand() % 101;
    }
}

void printConspiracies() {
    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        printf("%s (%d%%)\n", conspiracies[i].theory, conspiracies[i].probability);
    }
}

int main() {
    initialize();
    generateConspiracies();
    printConspiracies();
    return 0;
}