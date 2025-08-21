//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

// Function prototypes
void *generateTheory(void *arg);
void sleepRandom(int seconds);
char *randomElement(char *elements[], int size);
char *generateConspiracyTheory(char *theories[], int size);

char *theories[] = {
    "Aliens are controlling our thoughts through mobile devices.",
    "The moon landing was staged by a secret organization.",
    "Dinosaurs were genetically engineered by ancient civilizations.",
    "The internet is a ploy by the government to monitor citizens.",
    "Bigfoot is a time traveler from a parallel universe.",
    "The Earth is flat to conceal its true shape.",
    "Artificial intelligence will lead to robot overlords.",
    "Disney is brainwashing children with subliminal messages.",
    "The pyramids were built by extraterrestrial beings.",
    "Vaccines contain microchips for tracking purposes.",
};

char *locations[] = {
    "Area 51",
    "The Bermuda Triangle",
    "The Vatican",
    "Alaska",
    "Atlantis",
    "The Himalayas",
    "Antarctica",
    "New Zealand",
    "Stonehenge",
    "Mount Rushmore",
};

char *characters[] = {
    "a former astronaut",
    "a retired government official",
    "a scientist who vanished",
    "an unknown informant",
    "a conspiracy theorist",
    "an ancient monk",
    "a time traveler",
    "a whistleblower",
    "a rogue AI",
    "a cryptozoologist",
};

char *effects[] = {
    "to bring about global chaos.",
    "in order to control the world's population.",
    "to exploit Earth's resources without resistance.",
    "to distract us from the real issues.",
    "so that they can harvest our energy.",
    "to hide the truth about our origins.",
    "to unify the world under one ruler.",
    "to keep humanity in a perpetual state of fear.",
    "to rewrite history.",
    "to establish a new world order.",
};

int main() {
    srand(time(NULL)); // Seed random number generator

    pthread_t threads[10]; // Creating threads
    for (int i = 0; i < 10; i++) {
        if (pthread_create(&threads[i], NULL, generateTheory, NULL) != 0) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }
        sleepRandom(rand() % 3 + 1); // Random sleep between 1 to 3 seconds
    }

    // Join threads to ensure they complete
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *generateTheory(void *arg) {
    char theory[MAX_LENGTH];

    // Combine elements to create a unique conspiracy theory
    snprintf(theory, sizeof(theory), "%s in %s, claims that %s",
             randomElement(characters, sizeof(characters) / sizeof(characters[0])),
             randomElement(locations, sizeof(locations) / sizeof(locations[0])),
             generateConspiracyTheory(theories, sizeof(theories) / sizeof(theories[0])));

    printf("[Conspiracy Theory] %s\n", theory);

    pthread_exit(NULL);
}

void sleepRandom(int seconds) {
    sleep(seconds);
}

// Function to select a random element from an array
char *randomElement(char *elements[], int size) {
    return elements[rand() % size];
}

// Function to generate a conspiracy theory
char *generateConspiracyTheory(char *theories[], int size) {
    static char theory[MAX_LENGTH];
    snprintf(theory, sizeof(theory), "%s %s", randomElement(theories, size), randomElement(effects, sizeof(effects) / sizeof(effects[0])));
    return theory;
}