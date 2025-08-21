//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 512
#define NUM_SUBJECTS 10
#define NUM_ACTIONS 10
#define NUM_OBJECTS 10
#define NUM_CONCLUSIONS 10

const char *subjects[NUM_SUBJECTS] = {
    "The government",
    "Aliens from Mars",
    "The local pigeons",
    "Time travelers from 3025",
    "Bigfoot",
    "A secret society of cats",
    "Wizards hiding among us",
    "The weather balloons",
    "The Illuminati",
    "Artificial Intelligence"
};

const char *actions[NUM_ACTIONS] = {
    "are secretly controlling",
    "have formed an alliance with",
    "have been spotted with",
    "are harvesting the DNA of",
    "are planning to invade",
    "have banned the practice of",
    "are hiding the truth about",
    "have sent messages through",
    "are manipulating",
    "are inadvertently helping"
};

const char *objects[NUM_OBJECTS] = {
    "your thoughts",
    "the internet",
    "the global economy",
    "the ozone layer",
    "your pet goldfish",
    "time itself",
    "the weather patterns",
    "the stock market",
    "the moon landings",
    "the food supply"
};

const char *conclusions[NUM_CONCLUSIONS] = {
    "to bring about world domination!",
    "to ensure they remain in power forever!",
    "to create a distraction from reality!",
    "to manipulate our feelings!",
    "to ensure their survival!",
    "to harvest our sexual energy!",
    "to rewrite history!",
    "to make us forget the truth!",
    "to control the narrative!",
    "to achieve interdimensional travel!"
};

void generateTheory(char *theory) {
    int subjectIndex = rand() % NUM_SUBJECTS;
    int actionIndex = rand() % NUM_ACTIONS;
    int objectIndex = rand() % NUM_OBJECTS;
    int conclusionIndex = rand() % NUM_CONCLUSIONS;

    sprintf(theory, "%s %s %s %s", subjects[subjectIndex], actions[actionIndex], objects[objectIndex], conclusions[conclusionIndex]);
}

int main() {
    char theory[MAX_LENGTH];
    
    // Initialize random number generator
    srand(time(NULL));

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("---------------------------------------------------\n");
    
    for (int i = 0; i < 5; i++) { // Generate 5 theories
        generateTheory(theory);
        printf("Theory #%d: %s\n", i + 1, theory);
    }

    printf("---------------------------------------------------\n");
    printf("Remember folks, just because it's a theory, doesn't mean it's NOT true!\n");
    return 0;
}