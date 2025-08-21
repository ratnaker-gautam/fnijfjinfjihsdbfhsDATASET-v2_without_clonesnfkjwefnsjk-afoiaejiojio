//Falcon-180B DATASET v1.0 Category: System event logger ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_PLAYERS 10
#define MAX_LOG_SIZE 1000

typedef struct {
    char name[20];
    int score;
} Player;

typedef struct {
    char event[50];
    int playerId;
    time_t timestamp;
} LogEntry;

Player players[MAX_PLAYERS];
int numPlayers = 0;
LogEntry log[MAX_LOG_SIZE];
int numLogEntries = 0;

void addPlayer(char* name, int score) {
    strcpy(players[numPlayers].name, name);
    players[numPlayers].score = score;
    numPlayers++;
}

void logEvent(char* event, int playerId) {
    strcpy(log[numLogEntries].event, event);
    log[numLogEntries].playerId = playerId;
    time(&log[numLogEntries].timestamp);
    numLogEntries++;
}

void printLog() {
    for (int i = 0; i < numLogEntries; i++) {
        printf("%s - %s (%d) @ %s\n", log[i].event, players[log[i].playerId].name, log[i].playerId, ctime(&log[i].timestamp));
    }
}

void* playerThread(void* arg) {
    int playerId = *(int*) arg;
    char name[20];
    int score = 0;

    printf("Player %d connected\n", playerId);
    addPlayer("Player", score);

    while (1) {
        sleep(1);
        logEvent("Player scored", playerId);
        score++;
        if (score > 100) {
            printf("Player %d won the game!\n", playerId);
            break;
        }
    }

    return NULL;
}

int main() {
    int i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        addPlayer("Player", 0);
    }

    pthread_t threads[MAX_PLAYERS];

    for (i = 0; i < MAX_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, playerThread, (void*) &i);
    }

    for (i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    printLog();

    return 0;
}