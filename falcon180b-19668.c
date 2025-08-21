//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 100
#define MAX_NAMES 100
#define MAX_VERBS 50
#define MAX_NOUNS 50

typedef struct {
    char name[MAX_NAMES];
    char verb[MAX_VERBS];
    char noun[MAX_NOUNS];
} Conspiracy;

void generate_conspiracy(Conspiracy *conspiracy) {
    srand(time(NULL));

    conspiracy->name[0] = 'A' + rand() % 26;
    for (int i = 1; i < MAX_NAMES && conspiracy->name[i - 1]!= '\0'; ++i) {
        conspiracy->name[i] = 'A' + rand() % 26;
    }

    conspiracy->verb[0] = 'A' + rand() % 26;
    for (int i = 1; i < MAX_VERBS && conspiracy->verb[i - 1]!= '\0'; ++i) {
        conspiracy->verb[i] = 'A' + rand() % 26;
    }

    conspiracy->noun[0] = 'A' + rand() % 26;
    for (int i = 1; i < MAX_NOUNS && conspiracy->noun[i - 1]!= '\0'; ++i) {
        conspiracy->noun[i] = 'A' + rand() % 26;
    }

    conspiracy->name[MAX_NAMES - 1] = '\0';
    conspiracy->verb[MAX_VERBS - 1] = '\0';
    conspiracy->noun[MAX_NOUNS - 1] = '\0';
}

void print_conspiracy(const Conspiracy *conspiracy) {
    printf("The %s are %s the %s!\n", conspiracy->name, conspiracy->verb, conspiracy->noun);
}

int main(void) {
    Conspiracy conspiracy;

    generate_conspiracy(&conspiracy);
    print_conspiracy(&conspiracy);

    return 0;
}