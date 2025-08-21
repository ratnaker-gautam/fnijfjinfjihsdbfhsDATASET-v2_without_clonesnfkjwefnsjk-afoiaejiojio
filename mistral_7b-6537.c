//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: funny
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

// Function to make Polly talk
void polly_talk(char *phrase) {
    system("clear"); // Clear the terminal screen
    printf("\n\n");
    printf("----------------------------------\n");
    printf("|                                |\n");
    printf("|  __   _______  _______   __   |\n");
    printf("| /  | /  ___/ |/  ___/ |/  |  |\n");
    printf("|/__|/__/    |__|/__/  |__|  |\n");
    printf("|                |/____/                 |\n");
    printf("|                |_____|                 |\n");
    printf("----------------------------------\n");
    printf("\n");
    printf("Polly: %s\n", phrase);
    sleep(2); // Wait for 2 seconds before continuing
}

int main() {
    char *greeting = "Hello there, I'm Polly the parrot!";
    char *hunger = "I'm hungry, can you fetch me some nuts?";
    char *thirst = "I'm thirsty, can you bring me some water?";
    char *goodnight = "Goodnight, sleep tight!";

    int random_number;
    srand(time(NULL)); // Seed the random number generator

    while (1) { // Infinite loop for Polly's conversation
        random_number = rand() % 3; // Generate a random number between 0 and 2

        if (random_number == 0) {
            polly_talk(greeting);
        } else if (random_number == 1) {
            polly_talk(hunger);
        } else if (random_number == 2) {
            polly_talk(thirst);
        }

        printf("\nPress any key to continue...\n");
        getchar();
    }

    polly_talk(goodnight);

    return 0;
}