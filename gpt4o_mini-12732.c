//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PARTICIPANTS 10
#define MAX_DANCE_STEPS 5

typedef struct {
    char name[20];
    int energy;
} Participant;

typedef struct {
    char step[20];
    int duration;
} DanceStep;

void initializeParticipants(Participant participants[], int count);
void performDance(Participant participants[], int count);
void printSky(int stepCount);
void printParticipant(Participant p);

int main() {
    srand(time(NULL));

    Participant participants[MAX_PARTICIPANTS];
    int count = MAX_PARTICIPANTS;

    printf("In a world where letters and numbers twirl in the cosmic ballroom...\n");
    initializeParticipants(participants, count);
    performDance(participants, count);

    return 0;
}

void initializeParticipants(Participant participants[], int count) {
    const char *names[] = {"A", "B", "C", "1", "2", "3", "X", "Y", "Z", "0"};
    for (int i = 0; i < count; i++) {
        strcpy(participants[i].name, names[i]);
        participants[i].energy = rand() % 100 + 1; // Energy from 1 to 100
    }
}

void performDance(Participant participants[], int count) {
    DanceStep steps[MAX_DANCE_STEPS] = {
        {"Sway", 2},
        {"Spin", 3},
        {"Leap", 4},
        {"Twirl", 1},
        {"Bow", 2}
    };

    int totalSteps = sizeof(steps) / sizeof(steps[0]);
    int stepCount = 0;

    printf("\nThe participants are gathered, their energy pulsating like stardust...\n");
    
    for (int i = 0; i < count; i++) {
        printParticipant(participants[i]);
        stepCount = rand() % totalSteps;

        for (int j = 0; j < stepCount + 1; j++) {
            printf("%s performs a %s dance step for %d seconds.\n", participants[i].name, steps[j % totalSteps].step, steps[j % totalSteps].duration);
            printSky(stepCount);
        }
        
        printf("%s has finished dancing.\n\n", participants[i].name);
    }
}

void printSky(int stepCount) {
    printf("The sky swirls with colors as clouds of %d energy float above...\n", stepCount * 10);
    
    for (int i = 0; i < stepCount; i++) {
        printf("✨");
    }
    
    printf("\nIt's a magical sight that mesmerizes the numbers and letters alike.\n");
}

void printParticipant(Participant p) {
    printf("🌟 Participant: %s with energy: %d\n", p.name, p.energy);
}