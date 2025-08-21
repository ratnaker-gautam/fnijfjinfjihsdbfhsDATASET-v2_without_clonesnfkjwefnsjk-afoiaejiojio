//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 100
#define MAX_CONSPIRACY_WORDS 20
#define MAX_CONSPIRACIES 100
#define MAX_CONSPIRATORS 100

typedef struct {
    char name[MAX_CONSPIRACY_LENGTH];
    int length;
    int numWords;
    char words[MAX_CONSPIRACY_WORDS][MAX_CONSPIRACY_LENGTH];
} Conspiracy;

typedef struct {
    char name[MAX_CONSPIRACY_LENGTH];
    int numConspiracies;
    Conspiracy conspiracies[MAX_CONSPIRACIES];
} Conspirator;

Conspiracy generateConspiracy(int numWords) {
    Conspiracy conspiracy;
    conspiracy.length = rand() % MAX_CONSPIRACY_LENGTH + 1;
    conspiracy.numWords = numWords;

    for (int i = 0; i < conspiracy.numWords; i++) {
        conspiracy.words[i][0] = rand() % 26 + 'a';
        for (int j = 1; j < conspiracy.length; j++) {
            conspiracy.words[i][j] = rand() % 26 + 'a';
        }
    }

    strcpy(conspiracy.name, "");
    for (int i = 0; i < conspiracy.numWords; i++) {
        strcat(conspiracy.name, conspiracy.words[i]);
        strcat(conspiracy.name, " ");
    }

    return conspiracy;
}

Conspirator generateConspirator(int numConspiracies) {
    Conspirator conspirator;
    conspirator.numConspiracies = numConspiracies;

    for (int i = 0; i < conspirator.numConspiracies; i++) {
        conspirator.conspiracies[i] = generateConspiracy(rand() % MAX_CONSPIRACY_WORDS + 1);
    }

    return conspirator;
}

void printConspiracy(Conspiracy conspiracy) {
    printf("Conspiracy: %s\n", conspiracy.name);
}

void printConspirator(Conspirator conspirator) {
    printf("Conspirator: %s\n", conspirator.name);

    for (int i = 0; i < conspirator.numConspiracies; i++) {
        printConspiracy(conspirator.conspiracies[i]);
    }
}

int main() {
    srand(time(NULL));

    Conspirator conspirator = generateConspirator(rand() % MAX_CONSPIRACIES + 1);

    printf("Conspirator: %s\n", conspirator.name);
    printConspirator(conspirator);

    return 0;
}