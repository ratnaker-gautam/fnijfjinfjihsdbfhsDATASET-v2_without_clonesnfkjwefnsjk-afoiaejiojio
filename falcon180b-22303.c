//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LENGTH 20
#define MAX_CODE_LENGTH 7

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
    int colorCode;
} Player;

void initializePlayers(Player players[]) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "");
        players[i].score = 0;
        players[i].colorCode = rand() % 16777215; // Random color code between 0 and 16,777,215
    }
}

void printPlayers(Player players[]) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("%d. %s (%06X)\n", i + 1, players[i].name, players[i].colorCode);
    }
}

bool isValidName(char name[]) {
    for (int i = 0; i < strlen(name); i++) {
        if (!isalpha(name[i])) {
            return false;
        }
    }
    return true;
}

bool isValidCode(char code[]) {
    for (int i = 0; i < strlen(code); i++) {
        if (!isxdigit(code[i])) {
            return false;
        }
    }
    return true;
}

void convertCode(char code[], int colorCode) {
    sprintf(code, "#%06X", colorCode);
}

int main() {
    srand(time(NULL));
    Player players[MAX_PLAYERS];
    initializePlayers(players);

    int numPlayers;
    printf("Enter the number of players (1-10): ");
    scanf("%d", &numPlayers);

    if (numPlayers < 1 || numPlayers > MAX_PLAYERS) {
        printf("Invalid number of players.\n");
        return 1;
    }

    for (int i = 0; i < numPlayers; i++) {
        printf("Enter player %d's name: ", i + 1);
        scanf("%s", players[i].name);

        while (!isValidName(players[i].name)) {
            printf("Invalid name. Enter player %d's name: ", i + 1);
            scanf("%s", players[i].name);
        }
    }

    printf("\nPlayers:\n");
    printPlayers(players);

    char code[MAX_CODE_LENGTH];
    printf("\nEnter a color code: ");
    scanf("%s", code);

    while (!isValidCode(code)) {
        printf("Invalid color code. Enter a color code: ");
        scanf("%s", code);
    }

    int colorCode = strtol(code, NULL, 16);

    for (int i = 0; i < numPlayers; i++) {
        convertCode(players[i].name, colorCode);
        players[i].colorCode = colorCode;
    }

    printf("\nUpdated players:\n");
    printPlayers(players);

    return 0;
}