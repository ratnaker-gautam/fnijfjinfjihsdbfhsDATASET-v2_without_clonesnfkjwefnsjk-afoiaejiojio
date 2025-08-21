//Falcon-180B DATASET v1.0 Category: System event logger ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_EVENTS 1000

typedef struct {
    char name[50];
    int score;
} Player;

typedef struct {
    time_t timestamp;
    char event[100];
    Player* player;
} Event;

Player players[MAX_PLAYERS];
Event events[MAX_EVENTS];
int num_players = 0;
int num_events = 0;

void add_player(char* name, int score) {
    strcpy(players[num_players].name, name);
    players[num_players].score = score;
    num_players++;
}

void add_event(char* event, Player* player) {
    strcpy(events[num_events].event, event);
    events[num_events].player = player;
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s (%d)\n", ctime(&events[i].timestamp), events[i].event, events[i].player->score);
    }
}

int main() {
    add_player("Alice", 10);
    add_player("Bob", 20);
    add_event("Alice scored a point", &players[0]);
    add_event("Bob scored a point", &players[1]);
    print_events();
    return 0;
}