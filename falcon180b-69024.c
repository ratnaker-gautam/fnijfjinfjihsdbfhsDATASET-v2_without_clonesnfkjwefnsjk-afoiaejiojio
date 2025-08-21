//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_LOG_SIZE 1000

typedef struct {
    char name[20];
    int score;
} Player;

typedef struct {
    char event[50];
    int player1;
    int player2;
    int winner;
} LogEntry;

Player players[MAX_PLAYERS];
LogEntry log[MAX_LOG_SIZE];
int numPlayers = 0;
int numLogEntries = 0;

void init() {
    numPlayers = 0;
    numLogEntries = 0;
}

void addPlayer(char* name) {
    strcpy(players[numPlayers].name, name);
    players[numPlayers].score = 0;
    numPlayers++;
}

void addLogEntry(char* event, int player1, int player2, int winner) {
    strcpy(log[numLogEntries].event, event);
    log[numLogEntries].player1 = player1;
    log[numLogEntries].player2 = player2;
    log[numLogEntries].winner = winner;
    numLogEntries++;
}

void printPlayers() {
    printf("Players:\n");
    for (int i = 0; i < numPlayers; i++) {
        printf("%s - Score: %d\n", players[i].name, players[i].score);
    }
}

void printLog() {
    printf("Log:\n");
    for (int i = 0; i < numLogEntries; i++) {
        printf("%s - %s (%d) vs %s (%d) - Winner: %d\n", log[i].event, players[log[i].player1].name, log[i].player1, players[log[i].player2].name, log[i].player2, log[i].winner);
    }
}

void main() {
    init();
    addPlayer("Alice");
    addPlayer("Bob");
    addPlayer("Charlie");
    addPlayer("David");
    addLogEntry("Game 1", 0, 1, 0);
    addLogEntry("Game 2", 1, 2, 1);
    addLogEntry("Game 3", 2, 3, 2);
    addLogEntry("Game 4", 0, 2, 0);
    addLogEntry("Game 5", 1, 3, 1);
    printPlayers();
    printLog();
}