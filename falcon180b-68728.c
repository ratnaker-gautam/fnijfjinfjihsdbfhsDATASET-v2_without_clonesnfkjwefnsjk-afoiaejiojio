//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LENGTH 50
#define MAX_PATTERN_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char pattern[MAX_PATTERN_LENGTH];
    int score;
} Player;

void generatePattern(char* pattern, int length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        pattern[i] = charset[rand() % strlen(charset)];
    }
    pattern[length] = '\0';
}

int comparePatterns(const void* a, const void* b) {
    const char* patternA = *(const char**)a;
    const char* patternB = *(const char**)b;
    return strcmp(patternA, patternB);
}

int main() {
    int numPlayers;
    printf("Enter the number of players (1-10): ");
    scanf("%d", &numPlayers);
    if (numPlayers < 1 || numPlayers > MAX_PLAYERS) {
        printf("Invalid number of players.\n");
        return 1;
    }

    Player players[numPlayers];
    for (int i = 0; i < numPlayers; i++) {
        printf("Enter the name of player %d: ", i+1);
        scanf("%s", players[i].name);
        strcpy(players[i].pattern, "");
        players[i].score = 0;
    }

    int numPatterns;
    printf("Enter the number of patterns to generate (1-100): ");
    scanf("%d", &numPatterns);
    if (numPatterns < 1 || numPatterns > 100) {
        printf("Invalid number of patterns.\n");
        return 1;
    }

    char patterns[numPatterns][MAX_PATTERN_LENGTH];
    for (int i = 0; i < numPatterns; i++) {
        generatePattern(patterns[i], rand() % MAX_PATTERN_LENGTH + 1);
        printf("Pattern %d: %s\n", i+1, patterns[i]);
    }

    printf("\n");
    for (int i = 0; i < numPlayers; i++) {
        printf("Player %d's score: %d\n", i+1, players[i].score);
    }

    qsort(patterns, numPatterns, sizeof(char*), comparePatterns);

    for (int i = 0; i < numPatterns; i++) {
        printf("\nPattern %d: %s", i+1, patterns[i]);
        for (int j = 0; j < numPlayers; j++) {
            if (strcmp(patterns[i], players[j].pattern) == 0) {
                players[j].score++;
            }
        }
    }

    printf("\n");
    for (int i = 0; i < numPlayers; i++) {
        printf("Player %d's final score: %d\n", i+1, players[i].score);
    }

    return 0;
}