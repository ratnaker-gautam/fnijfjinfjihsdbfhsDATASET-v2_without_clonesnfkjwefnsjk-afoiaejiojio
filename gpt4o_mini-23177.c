//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

// Theories database
const char *topics[] = {
    "the moon landing",
    "the government",
    "big pharma",
    "aliens",
    "time travel",
    "5G technology",
    "the flat earth",
    "vaccine development",
    "celebrity secrets",
    "cryptocurrency"
};

const char *twists[] = {
    "was staged by Hollywood.",
    "is a distraction from the truth.",
    "is connected to ancient civilizations.",
    "is controlled by a secret society.",
    "contains hidden messages.",
    "was predicted in a long-lost manuscript.",
    "is causing mass mind control.",
    "was discovered through time travel experiments.",
    "is a cover for a bigger scheme.",
    "was initially an experiment gone wrong."
};

const char *solutions[] = {
    "We must unite to reveal the truth.",
    "We need to take back our freedom.",
    "It is essential to educate the masses.",
    "Seeking the lost archives can help.",
    "Connecting with whistleblowers is crucial.",
    "We have to investigate ancient sites.",
    "Networking with like-minded individuals is vital.",
    "Exposure through social media will help.",
    "More vigilant oversight on technology is necessary.",
    "Raising awareness can disrupt the status quo."
};

void *generate_conspiracy_theory(void *arg) {
    // Seed random number generator
    srand(time(NULL) ^ pthread_self()); // Unique seed for each thread
    int topic_index = rand() % (sizeof(topics) / sizeof(topics[0]));
    int twist_index = rand() % (sizeof(twists) / sizeof(twists[0]));
    int solution_index = rand() % (sizeof(solutions) / sizeof(solutions[0]));

    char theory[512];
    snprintf(theory, sizeof(theory), "Theory: %s %s Conclusion: %s", 
             topics[topic_index], twists[twist_index], solutions[solution_index]);
    
    printf("%s\n", theory);
    return NULL;
}

int main() {
    const int num_theories = 10;  // Number of conspiracy theories to generate
    pthread_t threads[num_theories];

    // Create worker threads for asynchronous generation of theories
    for (int i = 0; i < num_theories; i++) {
        if (pthread_create(&threads[i], NULL, generate_conspiracy_theory, NULL) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Join all threads to ensure they complete
    for (int i = 0; i < num_theories; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All conspiracy theories generated!\n");
    return 0;
}