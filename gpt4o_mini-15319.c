//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to simulate rolling a dice
int roll_dice(int sides) {
    return (rand() % sides) + 1;
}

// Function to log the roll result to a file
void log_roll(int roll_result) {
    FILE *log_file = fopen("dice_roll_log.txt", "a");
    if (log_file != NULL) {
        fprintf(log_file, "Roll result: %d\n", roll_result);
        fclose(log_file);
    } else {
        perror("Unable to open log file");
    }
}

// Function to simulate a survival scenario using rolls
void survival_challenge() {
    int used_resources = 0;
    int food_supply = 10;
    int ammo_supply = 5;
    
    printf("Welcome to the post-apocalyptic survival challenge.\n");
    printf("You are scavenging for resources in a desolate wasteland.\n");
    
    while (food_supply > 0 && ammo_supply > 0) {
        printf("\nYour current food supply: %d, Ammo supply: %d\n", food_supply, ammo_supply);
        printf("You need to roll to search for supplies (1d6).\n");

        int roll = roll_dice(6); // Simulating a 1d6 roll
        printf("You rolled: %d\n", roll);
        log_roll(roll);

        if (roll <= 2) {
            printf("You found nothing. Just dust and despair...\n");
        } else if (roll <= 4) {
            food_supply += roll; // Found food supplies
            printf("You found %d units of food!\n", roll);
        } else {
            ammo_supply += roll; // Found ammunition
            printf("You found %d units of ammo!\n", roll);
        }

        used_resources++;
        if (used_resources >= 3) {
            printf("You have scavenged enough for now. Time to rest.\n");
            break;
        }

        // Randomly simulate needing to use supplies
        if (rand() % 4 == 0) {
            if (ammo_supply > 0) {
                ammo_supply--;
                printf("You had to use 1 ammo to scare away a mutant creature!\n");
            } else {
                printf("Out of ammo! You barely escaped.\n");
            }
        }
        
        // Deplete food over time
        food_supply--;

        if (food_supply == 0) {
            printf("You have run out of food and succumbed to starvation...\n");
        }
        
        if (ammo_supply == 0 && food_supply > 0) {
            printf("Defenseless, you make a desperate run but a raider catches you...\n");
        }
    }

    if (food_supply <= 0 || ammo_supply <= 0) {
        printf("Your journey ends here. Survival was not meant to be.\n");
    } else {
        printf("You have gathered ample supplies and found a safe place to rest. Victory!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    survival_challenge(); // Start the survival challenge
    printf("Dirty hands and weary eyes - you survived another day in the wasteland.\n");

    return 0;
}