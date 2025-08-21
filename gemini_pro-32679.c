//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: post-apocalyptic
// Welcome to the Wasteland, where bits and bytes are the only currency.

#include <stdio.h>
#include <stdlib.h>

// Define some rusty constants
#define RUST_BITS    (1 << 0)
#define CORROSION_BITS (1 << 1)
#define DECAY_BITS    (1 << 2)
#define SALVAGE_BITS   (1 << 3)

// Every survivor has a status
typedef struct {
    int health;
    unsigned int status;
} survivor_t;

// Initialize a survivor with their initial health and status
survivor_t init_survivor(int health) {
    survivor_t survivor = {health, 0};
    return survivor;
}

// Scavenge for some loot and update the survivor's status
void scavenge(survivor_t *survivor) {
    // Roll the dice to see what we find
    int loot = rand() % 4;

    switch (loot) {
        case 0:
            survivor->status |= RUST_BITS;  // Found some rusty scrap metal
            break;
        case 1:
            survivor->status |= CORROSION_BITS;  // Found some corroded electronics
            break;
        case 2:
            survivor->status |= DECAY_BITS;  // Found some decayed plant matter
            break;
        case 3:
            survivor->status |= SALVAGE_BITS;  // Found some valuable salvage
            break;
    }
}

// Repair ourselves using the scavenged loot
void repair(survivor_t *survivor) {
    // Check if we have the right tools for the job
    if ((survivor->status & RUST_BITS) &&
        (survivor->status & CORROSION_BITS)) {
        survivor->status &= ~RUST_BITS;  // Remove the rust
        survivor->status &= ~CORROSION_BITS;  // Remove the corrosion
    }
    if ((survivor->status & DECAY_BITS) &&
        (survivor->status & SALVAGE_BITS)) {
        survivor->status &= ~DECAY_BITS;  // Remove the decay
        survivor->health += 10;  // Heal ourselves a bit
    }
}

// Print the survivor's status
void report_status(survivor_t *survivor) {
    printf("Health: %d\n", survivor->health);
    printf("Status:\n");
    if (survivor->status & RUST_BITS) printf(" - Rusty\n");
    if (survivor->status & CORROSION_BITS) printf(" - Corroded\n");
    if (survivor->status & DECAY_BITS) printf(" - Decayed\n");
    if (survivor->status & SALVAGE_BITS) printf(" - Salvaged\n");
}

int main() {
    // Create a survivor
    survivor_t survivor = init_survivor(100);

    // Scavenge for loot and repair ourselves
    for (int i = 0; i < 10; i++) {
        scavenge(&survivor);
        repair(&survivor);
    }

    // Report the survivor's status
    report_status(&survivor);

    return 0;
}