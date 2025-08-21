//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_CONSPIRACY_LENGTH 100

typedef struct {
    char *name;
    char *description;
} Conspiracy;

Conspiracy conspiracies[] = {
    {"The Illuminati", "A secret society that controls world events and governments."},
    {"Area 51", "A top-secret military base in Nevada where the US government studies extraterrestrial life and technology."},
    {"Flat Earth", "The belief that the Earth is flat, despite overwhelming evidence to the contrary."},
    {"Chemtrails", "The theory that the contrails left by airplanes are actually chemicals being sprayed into the atmosphere for nefarious purposes."},
    {"Moon Landing Hoax", "The belief that the Apollo moon landings were faked by the US government."},
    {"9/11 Conspiracy", "The theory that the September 11th terrorist attacks were orchestrated by the US government."},
    {"Lizard People", "The belief that shape-shifting reptilian aliens control world events and governments."},
    {"NWO", "The New World Order, a conspiracy theory about a secretive group of global elites who control world events and governments."}
};

void generate_conspiracy(char *conspiracy_name, char *conspiracy_description) {
    printf("Conspiracy Name: %s\n", conspiracy_name);
    printf("Conspiracy Description: %s\n\n", conspiracy_description);
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    int num_conspiracies = rand() % 8 + 1; // Generate between 1 and 8 conspiracies

    for (int i = 0; i < num_conspiracies; i++) {
        Conspiracy *conspiracy = &conspiracies[rand() % sizeof(conspiracies) / sizeof(Conspiracy)];
        char conspiracy_name[MAX_CONSPIRACY_LENGTH];
        char conspiracy_description[MAX_CONSPIRACY_LENGTH];

        strncpy(conspiracy_name, conspiracy->name, MAX_CONSPIRACY_LENGTH - 1);
        conspiracy_name[MAX_CONSPIRACY_LENGTH - 1] = '\0';

        strncpy(conspiracy_description, conspiracy->description, MAX_CONSPIRACY_LENGTH - 1);
        conspiracy_description[MAX_CONSPIRACY_LENGTH - 1] = '\0';

        for (int j = 0; j < strlen(conspiracy_name); j++) {
            conspiracy_name[j] = toupper(conspiracy_name[j]);
        }

        for (int j = 0; j < strlen(conspiracy_description); j++) {
            if (isalpha(conspiracy_description[j])) {
                conspiracy_description[j] = toupper(conspiracy_description[j]);
            }
        }

        generate_conspiracy(conspiracy_name, conspiracy_description);
    }

    return 0;
}