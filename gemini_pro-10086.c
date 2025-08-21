//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef enum {
    CLUE_PERSON = 0x01,     // Person involved in the crime
    CLUE_WEAPON = 0x02,     // Weapon used in the crime
    CLUE_LOCATION = 0x04,   // Location where the crime occurred
    CLUE_TIME = 0x08,       // Time when the crime occurred
    CLUE_MOTIVE = 0x10      // Motive for the crime
} ClueType;

typedef struct {
    char *name;
    ClueType type;
    bool value;
} Clue;

Clue clues[] = {
    { "Colonel Mustard", CLUE_PERSON, false },
    { "Lead Pipe", CLUE_WEAPON, false },
    { "Hall", CLUE_LOCATION, false },
    { "9:00 PM", CLUE_TIME, false },
    { "Revenge", CLUE_MOTIVE, false }
};

void GetClueFromUser(Clue *clue) {
    printf("Enter a %s: ", clue->name);
    char input[100];
    fgets(input, sizeof(input), stdin);
    clue->value = (strcmp(input, "true") == 0);
}

void PrintSuspect(Clue *clues) {
    printf("The culprit is: ");
    for (int i = 0; i < sizeof(clues) / sizeof(Clue); i++) {
        if (clues[i].value) {
            printf("%s\n", clues[i].name);
        }
    }
}

int main() {
    printf("Sherlock Holmes here!\n");
    printf("I need your assistance with a murder investigation.\n");
    printf("Gather some clues and enter them below.\n");

    for (int i = 0; i < sizeof(clues) / sizeof(Clue); i++) {
        GetClueFromUser(&clues[i]);
    }

    // TODO: Use bitwise operations to analyze the clues and solve the case

    PrintSuspect(clues);

    return 0;
}