//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

// Define the number of towers
#define NUM_TOWERS 3

// Define the maximum number of disks
#define MAX_DISKS 10

// Define the tower names
char *tower_names[] = {"Tower 1", "Tower 2", "Tower 3"};

// Define the disk names
char *disk_names[] = {"Disk 1", "Disk 2", "Disk 3", "Disk 4", "Disk 5", "Disk 6", "Disk 7", "Disk 8", "Disk 9", "Disk 10"};

// Define the tower data structure
typedef struct tower {
    char *name;
    int num_disks;
    int *disks;
} tower;

// Define the game data structure
typedef struct game {
    tower towers[NUM_TOWERS];
    int num_disks;
} game;

// Initialize the game
void init_game(game *g) {
    // Initialize the towers
    for (int i = 0; i < NUM_TOWERS; i++) {
        g->towers[i].name = tower_names[i];
        g->towers[i].num_disks = 0;
        g->towers[i].disks = NULL;
    }

    // Initialize the number of disks
    g->num_disks = MAX_DISKS;

    // Create the disks
    for (int i = 0; i < g->num_disks; i++) {
        g->towers[0].disks[i] = disk_names[i];
    }

    // Update the number of disks on the first tower
    g->towers[0].num_disks = g->num_disks;
}

// Print the game
void print_game(game *g) {
    // Print the towers
    for (int i = 0; i < NUM_TOWERS; i++) {
        printf("%s:", g->towers[i].name);
        for (int j = 0; j < g->towers[i].num_disks; j++) {
            printf(" %s", g->towers[i].disks[j]);
        }
        printf("\n");
    }

    // Print a newline
    printf("\n");
}

// Move a disk from one tower to another
void move_disk(game *g, int from_tower, int to_tower) {
    // Get the from and to towers
    tower *from = &g->towers[from_tower];
    tower *to = &g->towers[to_tower];

    // Check if the move is valid
    if (from->num_disks == 0 || (to->num_disks > 0 && from->disks[from->num_disks - 1] > to->disks[to->num_disks - 1])) {
        return;
    }

    // Move the disk
    to->disks[to->num_disks] = from->disks[from->num_disks - 1];
    to->num_disks++;
    from->num_disks--;
}

// Solve the game
void solve_game(game *g) {
    // Solve the game recursively
    solve_game_helper(g, 0, 1, 2);
}

// Solve the game recursively
void solve_game_helper(game *g, int from_tower, int to_tower, int aux_tower) {
    // Check if the game is solved
    if (g->towers[to_tower].num_disks == g->num_disks) {
        return;
    }

    // Move the top disk from the from tower to the aux tower
    move_disk(g, from_tower, aux_tower);

    // Print the game
    print_game(g);

    // Solve the game recursively
    solve_game_helper(g, aux_tower, to_tower, from_tower);

    // Move the top disk from the aux tower to the to tower
    move_disk(g, aux_tower, to_tower);

    // Print the game
    print_game(g);

    // Solve the game recursively
    solve_game_helper(g, from_tower, to_tower, aux_tower);
}

// Main function
int main() {
    // Create the game
    game g;

    // Initialize the game
    init_game(&g);

    // Print the game
    print_game(&g);

    // Solve the game
    solve_game(&g);

    return 0;
}