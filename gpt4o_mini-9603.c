//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_CHAR 256

// Function to generate a random number
int getRandomNumber(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Function to pick a random element from an array
const char* pickRandom(const char* arr[], int size) {
    return arr[getRandomNumber(0, size - 1)];
}

// Generate a unique conspiracy theory
void generateConspiracyTheory(char* output) {
    const char* subjects[] = {
        "aliens",
        "time travelers",
        "reptilian overlords",
        "bigfoot",
        "the moon landing",
        "global warming",
        "the federal reserve",
        "secret societies",
        "ghosts",
        "AI robots"
    };
    
    const char* actions[] = {
        "control",
        "observe",
        "manipulate",
        "monitor",
        "alter",
        "influence",
        "spy on",
        "destroy",
        "create",
        "distract"
    };
    
    const char* objects[] = {
        "the government",
        "the media",
        "the education system",
        "the food supply",
        "the weather patterns",
        "the stock market",
        "the internet",
        "celebrities",
        "history books",
        "social networks"
    };
    
    const char* styles[] = {
        "and they always use donuts as bribes!",
        "but they can't resist a good game of chess!",
        "to distract us from the true challenges we face!",
        "meanwhile, they're secretly hosting parties in Area 51!",
        "to keep humanity in the dark and away from the truth!",
        "but they underestimate our love for cupcakes!",
        "while evading capture with roller skates!",
        "and they plan to reveal their secrets during the next eclipse!",
        "except on full moons, when they prefer to dance!",
        "and they can't help but communicate in rhymes!"
    };
    
    int subjectIndex = getRandomNumber(0, sizeof(subjects)/sizeof(subjects[0]) - 1);
    int actionIndex = getRandomNumber(0, sizeof(actions)/sizeof(actions[0]) - 1);
    int objectIndex = getRandomNumber(0, sizeof(objects)/sizeof(objects[0]) - 1);
    int styleIndex = getRandomNumber(0, sizeof(styles)/sizeof(styles[0]) - 1);
    
    sprintf(output, "Conspiracy Theory: %s %s %s %s", 
            subjects[subjectIndex], 
            actions[actionIndex], 
            objects[objectIndex],
            styles[styleIndex]);
}

// Main function
int main() {
    srand(time(0)); // Seed for random number generation

    printf("Welcome to the Happy Conspiracy Theory Generator!\n");
    printf("Let’s have some fun crafting theories that will spark your imagination!\n");
    printf("-----------------------------------------------------\n");

    for(int i = 0; i < MAX_THEORIES; i++) {
        char theory[MAX_CHAR];
        generateConspiracyTheory(theory);
        printf("%s\n", theory);
    }

    printf("-----------------------------------------------------\n");
    printf("Thanks for participating in this whimsical adventure!\n");
    printf("Remember, while some theories may sound wild, your creativity is the limit!\n");
    printf("Have a wonderful day!\n");

    return 0;
}