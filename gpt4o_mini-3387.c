//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_PHRASES 10
#define MAX_SPECULATIONS 5

const char *theories[MAX_THEORIES] = {
    "The moon landing was staged in a Hollywood basement.",
    "Birds are actually government drones used to spy on citizens.",
    "The earth is flat, and all images from space are fabricated.",
    "COVID-19 was deliberately released to control the population.",
    "Aliens are among us, disguised as our leaders.",
    "The Great Wall of China is a cover for a giant alien portal.",
    "The Titanic sinking was an insurance fraud plot.",
    "Dinosaurs never existed; their fossils are planted by scientists.",
    "Elvis is alive and living in Antarctica.",
    "The internet was invented by aliens to track humanity."
};

const char *phrases[MAX_PHRASES] = {
    "What if",
    "Imagine a world where",
    "Have you ever wondered if",
    "Consider the possibility that",
    "Could it be that"
};

const char *speculations[MAX_SPECULATIONS] = {
    "the government knows more than they let on.",
    "the truth is hidden in plain sight.",
    "media manipulation is the name of the game.",
    "the elite are controlling our thoughts.",
    "history is written by the victors."
};

void generate_conspiracy_theory() {
    int theory_index = rand() % MAX_THEORIES;
    int phrase_index = rand() % MAX_PHRASES;
    int speculation_index = rand() % MAX_SPECULATIONS;
    
    printf("%s %s, %s\n", phrases[phrase_index], theories[theory_index], speculations[speculation_index]);
}

int main() {
    srand(time(NULL));
    char choice;

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Press 'g' to generate a new conspiracy theory or 'q' to quit.\n");

    while (1) {
        printf("Your choice: ");
        choice = getchar();
        getchar(); // Consume newline character 

        if (choice == 'g') {
            generate_conspiracy_theory();
        } else if (choice == 'q') {
            printf("Thank you for using the Conspiracy Theory Generator! Stay curious!\n");
            break;
        } else {
            printf("Invalid choice. Please press 'g' to generate or 'q' to quit.\n");
        }
    }

    return 0;
}