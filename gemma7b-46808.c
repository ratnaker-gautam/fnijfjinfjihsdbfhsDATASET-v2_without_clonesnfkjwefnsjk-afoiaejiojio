//Gemma-7B DATASET v1.0 Category: Building a CSV Reader ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_Players 4

typedef struct Player {
    char name[20];
    int score;
    int position;
} Player;

Player players[MAX_Players];

void initializePlayers() {
    for (int i = 0; i < MAX_Players; i++) {
        players[i].name[0] = '\0';
        players[i].score = 0;
        players[i].position = 0;
    }
}

void readCSVFile(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return;
    }

    char line[256];
    int lineNumber = 0;
    while (fgets(line, 256, fp) != NULL) {
        lineNumber++;
        char *data = strtok(line, ",");

        for (int i = 0; data; i++) {
            switch (lineNumber) {
                case 1:
                    strcpy(players[i].name, data);
                    break;
                case 2:
                    players[i].score = atoi(data);
                    break;
                case 3:
                    players[i].position = atoi(data);
                    break;
            }
            data = strtok(NULL, ",");
        }
    }

    fclose(fp);
}

int main() {
    initializePlayers();
    readCSVFile("players.csv");

    // Print the players' information
    for (int i = 0; i < MAX_Players; i++) {
        printf("%s has a score of %d and is in position %d.\n", players[i].name, players[i].score, players[i].position);
    }

    return 0;
}