//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DISKS 5
#define MAX_PLAYERS 2

// Define a struct to represent a disk
struct disk {
    int value;
    int position;
};

// Define a struct to represent a player
struct player {
    int score;
    struct disk* disks[NUM_DISKS];
};

// Define a function to initialize the disks
void init_disks(struct disk* disks) {
    for (int i = 0; i < NUM_DISKS; i++) {
        disks[i].value = i + 1;
        disks[i].position = -1;
    }
}

// Define a function to initialize the players
void init_players(struct player* players) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].score = 0;
        for (int j = 0; j < NUM_DISKS; j++) {
            players[i].disks[j] = NULL;
        }
    }
}

// Define a function to shuffle the disks
void shuffle_disks(struct disk* disks) {
    for (int i = 0; i < NUM_DISKS; i++) {
        int random_index = rand() % NUM_DISKS;
        struct disk temp = disks[i];
        disks[i] = disks[random_index];
        disks[random_index] = temp;
    }
}

// Define a function to move a disk from one tower to another
void move_disk(struct disk* disk, int from_tower, int to_tower) {
    // Check if the disk is already on the target tower
    if (disk->position == to_tower) {
        return;
    }

    // Check if the target tower is not empty
    if (disk->position != -1) {
        // Check if the disk value is less than or equal to the top disk value on the target tower
        if (disk->value <= disk->position) {
            // Move the disk
            disk->position = to_tower;
        }
    }
}

// Define a function to check if the game is over
int is_game_over(struct player* players) {
    // Check if all disks are on the same tower
    for (int i = 0; i < NUM_DISKS; i++) {
        if (players[0].disks[i]->position != players[1].disks[i]->position) {
            return 0;
        }
    }

    // Check if all disks are in the correct order
    for (int i = 0; i < NUM_DISKS; i++) {
        if (players[0].disks[i]->value != players[1].disks[i]->value) {
            return 0;
        }
    }

    // Game is over
    return 1;
}

int main() {
    // Initialize the disks and players
    struct disk disks[NUM_DISKS];
    init_disks(disks);
    struct player players[MAX_PLAYERS];
    init_players(players);

    // Shuffle the disks
    shuffle_disks(disks);

    // Print the initial state of the game
    printf("Initial state:\n");
    for (int i = 0; i < NUM_DISKS; i++) {
        printf("Disk %d: %d\n", i + 1, disks[i].value);
    }

    // Play the game
    while (!is_game_over(players)) {
        // Ask for the player's move
        printf("Player 1, please enter your move: ");
        int from_tower;
        scanf("%d", &from_tower);
        printf("Player 2, please enter your move: ");
        int to_tower;
        scanf("%d", &to_tower);

        // Move the disk
        move_disk(&disks[from_tower], from_tower, to_tower);

        // Print the updated state of the game
        printf("Updated state:\n");
        for (int i = 0; i < NUM_DISKS; i++) {
            printf("Disk %d: %d\n", i + 1, disks[i].value);
        }
    }

    // Print the final state of the game
    printf("Final state:\n");
    for (int i = 0; i < NUM_DISKS; i++) {
        printf("Disk %d: %d\n", i + 1, disks[i].value);
    }

    return 0;
}