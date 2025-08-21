//Falcon2-11B DATASET v1.0 Category: Fitness Tracker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_OF_PLAYERS 10

typedef struct {
    int weight;
    int age;
    int gender;
    int height;
} Player;

typedef struct {
    Player players[MAX_NUM_OF_PLAYERS];
    int num_of_players;
} MultiPlayerFitnessTracker;

void initialize_tracker(MultiPlayerFitnessTracker* tracker) {
    tracker->num_of_players = 0;
}

void add_player(MultiPlayerFitnessTracker* tracker, Player player) {
    if (tracker->num_of_players < MAX_NUM_OF_PLAYERS) {
        tracker->players[tracker->num_of_players] = player;
        tracker->num_of_players++;
    } else {
        printf("Cannot add more players, maximum number of players reached.\n");
    }
}

void display_player_info(MultiPlayerFitnessTracker* tracker, int player_index) {
    if (player_index >= 0 && player_index < tracker->num_of_players) {
        printf("Player %d:\n", player_index + 1);
        printf("Weight: %d\n", tracker->players[player_index].weight);
        printf("Age: %d\n", tracker->players[player_index].age);
        printf("Gender: %s\n", (tracker->players[player_index].gender == 1)? "Male" : "Female");
        printf("Height: %d\n", tracker->players[player_index].height);
    } else {
        printf("Invalid player index.\n");
    }
}

void display_all_player_info(MultiPlayerFitnessTracker* tracker) {
    for (int i = 0; i < tracker->num_of_players; i++) {
        printf("Player %d:\n", i + 1);
        printf("Weight: %d\n", tracker->players[i].weight);
        printf("Age: %d\n", tracker->players[i].age);
        printf("Gender: %s\n", (tracker->players[i].gender == 1)? "Male" : "Female");
        printf("Height: %d\n", tracker->players[i].height);
    }
}

void update_player_info(MultiPlayerFitnessTracker* tracker, int player_index, Player new_player) {
    if (player_index >= 0 && player_index < tracker->num_of_players) {
        tracker->players[player_index] = new_player;
    } else {
        printf("Invalid player index.\n");
    }
}

void delete_player(MultiPlayerFitnessTracker* tracker, int player_index) {
    if (player_index >= 0 && player_index < tracker->num_of_players) {
        for (int i = player_index; i < tracker->num_of_players - 1; i++) {
            tracker->players[i] = tracker->players[i + 1];
        }
        tracker->num_of_players--;
    } else {
        printf("Invalid player index.\n");
    }
}

void main() {
    MultiPlayerFitnessTracker tracker;
    initialize_tracker(&tracker);

    srand(time(NULL));

    Player player1, player2, player3;

    player1.weight = rand() % 100 + 1;
    player1.age = rand() % 100 + 1;
    player1.gender = rand() % 2 == 0? 0 : 1;
    player1.height = rand() % 200 + 1;

    player2.weight = rand() % 100 + 1;
    player2.age = rand() % 100 + 1;
    player2.gender = rand() % 2 == 0? 0 : 1;
    player2.height = rand() % 200 + 1;

    player3.weight = rand() % 100 + 1;
    player3.age = rand() % 100 + 1;
    player3.gender = rand() % 2 == 0? 0 : 1;
    player3.height = rand() % 200 + 1;

    add_player(&tracker, player1);
    add_player(&tracker, player2);
    add_player(&tracker, player3);

    printf("Initial Player Info:\n");
    display_all_player_info(&tracker);

    printf("\n");

    printf("Updating Player 1 Info:\n");
    update_player_info(&tracker, 0, player1);
    display_all_player_info(&tracker);

    printf("\n");

    printf("Deleting Player 2 Info:\n");
    delete_player(&tracker, 1);
    display_all_player_info(&tracker);

    printf("\n");

    printf("Updating Player 1 Info:\n");
    update_player_info(&tracker, 0, player1);
    display_all_player_info(&tracker);

    printf("\n");

    printf("Deleting Player 3 Info:\n");
    delete_player(&tracker, 2);
    display_all_player_info(&tracker);

    printf("\n");
}