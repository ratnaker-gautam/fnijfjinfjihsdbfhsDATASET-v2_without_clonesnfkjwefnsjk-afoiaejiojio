//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_LENGTH 256

typedef struct {
    char *topic;
    char *method;
    char *entity;
} ConspiracyTheory;

void initialize_theories(ConspiracyTheory theories[]) {
    theories[0] = (ConspiracyTheory){"aliens", "manipulating", "governments"};
    theories[1] = (ConspiracyTheory){"the moon landing", "was staged by", "NASA"};
    theories[2] = (ConspiracyTheory){"weather patterns", "are controlled by", "HAARP"};
    theories[3] = (ConspiracyTheory){"5G technology", "is a cover for", "surveillance"};
    theories[4] = (ConspiracyTheory){"vaccination", "aims to reduce", "global population"};
    theories[5] = (ConspiracyTheory){"ancient civilizations", "held secrets from", "the elite class"};
    theories[6] = (ConspiracyTheory){"financial crises", "are orchestrated by", "big banks"};
    theories[7] = (ConspiracyTheory){"global warming", "is a myth created by", "scientists"};
    theories[8] = (ConspiracyTheory){"celebrities", "are actually", "lizard people"};
    theories[9] = (ConspiracyTheory){"artificial intelligence", "will enslave", "humanity"};
}

void generate_conspiracy_theory(ConspiracyTheory theories[]) {
    int random_index = rand() % MAX_THEORIES;
    ConspiracyTheory theory = theories[random_index];

    printf("Conspiracy Theory:\n");
    printf("  Topic: %s\n", theory.topic);
    printf("  Method: %s\n", theory.method);
    printf("  Entity: %s\n", theory.entity);
    printf("  Conclusion: \n");
    printf("  -------------------\n");
    printf("  This theory suggests that %s %s %s for their own purposes.\n\n", 
           theory.topic, theory.method, theory.entity);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    ConspiracyTheory theories[MAX_THEORIES];

    initialize_theories(theories);

    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Press ENTER to generate a random conspiracy theory, or type 'exit' to quit.\n");

    char input[MAX_LENGTH];
    while (1) {
        // Wait for user input
        fgets(input, MAX_LENGTH, stdin);
        
        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting the Conspiracy Theory Generator. Stay vigilant!\n");
            break;
        }
        
        generate_conspiracy_theory(theories);
    }

    return 0;
}