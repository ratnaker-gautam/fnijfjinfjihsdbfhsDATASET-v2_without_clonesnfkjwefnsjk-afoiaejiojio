//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: random
// Haunted House Simulator in C

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10
#define NUM_PLAYERS 5
#define MAX_DISTANCE 100

// Function prototypes
void init_rooms(int rooms[][2]);
void init_players(int players[][2]);
void print_rooms(int rooms[][2]);
void print_players(int players[][2]);
void update_rooms(int rooms[][2]);
void update_players(int players[][2], int rooms[][2]);
int get_distance(int x1, int y1, int x2, int y2);

int main() {
    // Initialize the rooms and players
    int rooms[NUM_ROOMS][2] = {0};
    int players[NUM_PLAYERS][2] = {0};
    init_rooms(rooms);
    init_players(players);

    // Print the initial state of the game
    print_rooms(rooms);
    print_players(players);

    // Update the game state
    update_rooms(rooms);
    update_players(players, rooms);

    // Print the updated state of the game
    print_rooms(rooms);
    print_players(players);

    return 0;
}

void init_rooms(int rooms[][2]) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i][0] = rand() % MAX_DISTANCE;
        rooms[i][1] = rand() % MAX_DISTANCE;
    }
}

void init_players(int players[][2]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i][0] = rand() % MAX_DISTANCE;
        players[i][1] = rand() % MAX_DISTANCE;
    }
}

void print_rooms(int rooms[][2]) {
    printf("Rooms: \n");
    for (int i = 0; i < NUM_ROOMS; i++) {
        printf("Room %d: (%d, %d)\n", i + 1, rooms[i][0], rooms[i][1]);
    }
}

void print_players(int players[][2]) {
    printf("Players: \n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: (%d, %d)\n", i + 1, players[i][0], players[i][1]);
    }
}

void update_rooms(int rooms[][2]) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i][0] = rand() % MAX_DISTANCE;
        rooms[i][1] = rand() % MAX_DISTANCE;
    }
}

void update_players(int players[][2], int rooms[][2]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_ROOMS; j++) {
            int distance = get_distance(players[i][0], players[i][1], rooms[j][0], rooms[j][1]);
            if (distance < 5) {
                players[i][0] = rooms[j][0];
                players[i][1] = rooms[j][1];
            }
        }
    }
}

int get_distance(int x1, int y1, int x2, int y2) {
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}