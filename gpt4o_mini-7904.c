//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

#define MAX_CLAUSES 5
#define MAX_SUSPECTS 3

typedef struct {
    char name[50];
    char alibi[100];
    int motiveScore;
} Suspect;

void displayClues(Suspect suspects[], int totalSuspects) {
    printf("Clues gathered:\n");
    for(int i = 0; i < totalSuspects; i++) {
        printf("Suspect: %s\n", suspects[i].name);
        printf("Alibi: %s\n", suspects[i].alibi);
        printf("Motive Score: %d\n\n", suspects[i].motiveScore);
    }
}

int findGuiltySuspect(Suspect suspects[], int totalSuspects) {
    int maxScore = -1;
    int guiltyIndex = -1;

    for(int i = 0; i < totalSuspects; i++) {
        if(suspects[i].motiveScore > maxScore) {
            maxScore = suspects[i].motiveScore;
            guiltyIndex = i;
        }
    }

    return guiltyIndex;
}

int main() {
    Suspect suspects[MAX_SUSPECTS] = {
        {"James Moriarty", "Claims he was in the library reading.", 8},
        {"Irene Adler", "She was visiting an old friend during the incident.", 4},
        {"Professor Mycroft", "He asserts he was at a museum exhibition.", 6}
    };

    int totalSuspects = 3;
    printf("Welcome to the Sherlock Holmes Mystery!\n");
    printf("You must deduce the guilty suspect based on the clues provided.\n\n");

    // Display the clues to the user
    displayClues(suspects, totalSuspects);

    // Identify the guilty suspect
    int guiltySuspectIndex = findGuiltySuspect(suspects, totalSuspects);
    if (guiltySuspectIndex != -1) {
        printf("After considering the clues, Sherlock Holmes deduces that the guilty suspect is: %s\n", suspects[guiltySuspectIndex].name);
        printf("Motive: %d\n", suspects[guiltySuspectIndex].motiveScore);
    } else {
        printf("No suspect could be determined as guilty based on the clues.\n");
    }

    return 0;
}