//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ELEMENTS 10
#define MAX_LENGTH 100

char* secretors[] = {
    "squirrels",
    "aliens",
    "lizard people",
    "robots",
    "toasters",
    "garden gnomes",
    "unicorns",
    "the Illuminati",
    "cows",
    "emojis"
};

char* actions[] = {
    "are stealing the world's WiFi",
    "are controlling our thoughts with their mind rays",
    "have infiltrated our governments",
    "are hoarding all the avocados",
    "are plotting to overthrow the internet",
    "are responsible for missing socks in the laundry",
    "made TikTok popular to distract us",
    "are secretly running the stock market",
    "are the true rulers of the moon",
    "cause traffic jams to test our sanity"
};

char* locations[] = {
    "in your attic",
    "underneath your bed",
    "in Area 51",
    "at Starbucks",
    "in the Bermuda Triangle",
    "on a distant planet called Flurbok",
    "inside your smartphone",
    "behind the couch",
    "in a secret bunker",
    "at your local pizza shop"
};

char* consequences[] = {
    "which could lead to global avocado shortages",
    "thus causing your morning coffee to become sentient",
    "resulting in cats becoming the ultimate overlords",
    "which would turn all pets into secret agents",
    "leading to an invasion of rogue garden gnomes",
    "and making all clocks run backward",
    "and forcing everyone to wear socks on their hands",
    "resulting in an endless supply of unaccompanied socks",
    "thereby causing a massive shortage of toilet paper",
    "which will turn us all into dancing zombies"
};

void generate_conspiracy_theory(char* theory) {
    int secretor_index = rand() % NUM_ELEMENTS;
    int action_index = rand() % NUM_ELEMENTS;
    int location_index = rand() % NUM_ELEMENTS;
    int consequence_index = rand() % NUM_ELEMENTS;

    sprintf(theory, "Have you heard? %s %s %s, %s! Isn't that wild?", 
            secretors[secretor_index], 
            actions[action_index], 
            locations[location_index], 
            consequences[consequence_index]);
}

int main() {
    srand(time(NULL)); // Seed the random generator
    char conspiracy[MAX_LENGTH];

    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("Press enter to generate a conspiracy theory. Type 'exit' to quit.\n");

    while (1) {
        char command[MAX_LENGTH];
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove the newline character

        if (strcmp(command, "exit") == 0) {
            printf("Thanks for using the Conspiracy Theory Generator. Stay suspicious!\n");
            break;
        }

        generate_conspiracy_theory(conspiracy);
        printf("%s\n", conspiracy);
    }

    return 0;
}