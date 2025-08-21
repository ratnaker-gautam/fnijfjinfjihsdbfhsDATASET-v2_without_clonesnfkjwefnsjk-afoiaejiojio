//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PLAYERS 10
#define MAX_EVENTS 1000

typedef struct {
    char name[20];
    int score;
} Player;

typedef struct {
    int type;
    int player1;
    int player2;
    int timestamp;
} Event;

Player players[MAX_PLAYERS];
Event events[MAX_EVENTS];
int num_players = 0;
int num_events = 0;

void init() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "");
        players[i].score = 0;
    }
    for (int i = 0; i < MAX_EVENTS; i++) {
        events[i].type = 0;
        events[i].player1 = 0;
        events[i].player2 = 0;
        events[i].timestamp = 0;
    }
}

void add_player(char* name) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (strcmp(players[i].name, "") == 0) {
            strcpy(players[i].name, name);
            num_players++;
            return;
        }
    }
}

void add_event(int type, int player1, int player2) {
    if (num_events >= MAX_EVENTS) {
        return;
    }
    events[num_events].type = type;
    events[num_events].player1 = player1;
    events[num_events].player2 = player2;
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("Event %d: Type %d, Players (%d, %d), Timestamp %ld\n", i, events[i].type, events[i].player1, events[i].player2, events[i].timestamp);
    }
}

int main() {
    init();
    add_player("Alice");
    add_player("Bob");
    add_player("Charlie");
    add_event(1, 0, 1);
    add_event(2, 1, 2);
    print_events();
    return 0;
}