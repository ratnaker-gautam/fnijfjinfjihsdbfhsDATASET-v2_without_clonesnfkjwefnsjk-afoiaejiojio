//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 100
#define MAX_LENGTH 256

typedef struct {
    char theory[MAX_LENGTH];
} ConspiracyTheory;

void initTheories(ConspiracyTheory theories[], int count) {
    const char *subjects[] = {
        "aliens", "Bigfoot", "government", "media", "handling of",
        "pharmaceutical companies", "time travelers", "celebrity clones", 
        "artificial intelligence", "secret societies", "secret projects", 
        "interdimensional beings", "the moon landing", "cryptids", 
        "ancient aliens", "the Illuminati", "global warming", 
        "financial institutions", "5G technology", "vaccine development"
    };
    
    const char *actions[] = {
        "are controlling", "are hiding", "want you to believe",
        "created", "are planning to disclose", "cover up", 
        "engineered", "manipulated", "monitor", "are exploiting"
    };

    const char *objectives[] = {
        "to control humanity", "to eliminate free will", 
        "to harvest energy", "to create a new world order", 
        "to sell you unnecessary products", "to alter your memories", 
        "to spy on every citizen", "to shift the global economy"
    };

    srand(time(0)); // Seed the random number generator

    for (int i = 0; i < count; i++) {
        snprintf(theories[i].theory, MAX_LENGTH, 
                 "%s %s %s.",
                 subjects[rand() % (sizeof(subjects) / sizeof(subjects[0]))],
                 actions[rand() % (sizeof(actions) / sizeof(actions[0]))],
                 objectives[rand() % (sizeof(objectives) / sizeof(objectives[0]))]);
    }
}

void printRandomTheory(ConspiracyTheory theories[], int count) {
    int index = rand() % count;
    printf("Conspiracy Theory #%d: %s\n", index + 1, theories[index].theory);
}

int main() {
    ConspiracyTheory theories[MAX_THEORIES];
    int theory_count = 10; // Generate 10 theories

    initTheories(theories, theory_count);
    
    char continue_option;
    do {
        printRandomTheory(theories, theory_count);
        
        printf("\nWould you like to see another conspiracy theory? (Y/N): ");
        scanf(" %c", &continue_option); // space before %c to skip whitespace
        continue_option = tolower(continue_option);
        
    } while (continue_option == 'y');

    printf("Thank you for exploring the wild conspiracies! Stay aware!\n");
    return 0;
}