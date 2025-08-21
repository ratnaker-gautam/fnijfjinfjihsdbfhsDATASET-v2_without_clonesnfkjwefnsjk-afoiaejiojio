//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_DETAILS 5
#define MAX_STRING_LENGTH 256

// Define the structure for a conspiracy theory
typedef struct {
    char theory[MAX_STRING_LENGTH];
    char details[MAX_DETAILS][MAX_STRING_LENGTH];
} ConspiracyTheory;

// Function to generate a random conspiracy theory
void generate_theory(ConspiracyTheory *theory) {
    char *themes[] = {
        "aliens",
        "Bigfoot",
        "the moon landing",
        "Illuminati",
        "the Bermuda Triangle",
        "time travel",
        "flat earth",
        "government surveillance",
        "vaccines",
        "cryptids"
    };
    
    char *details[] = {
        "are controlling our minds",
        "have infiltrated our government",
        "are using technology to observe us",
        "were here long before civilization began",
        "are hiding in plain sight",
        "are creating false flags to control the population",
        "are responsible for all unexplained phenomena",
        "are breeding with humans to take over",
        "are responsible for climate change",
        "are secretly funding world wars"
    };

    // Randomly pick a theme
    strcpy(theory->theory, themes[rand() % (sizeof(themes) / sizeof(themes[0]))]);
    
    // Randomly pick details
    for (int i = 0; i < MAX_DETAILS; i++) {
        strcpy(theory->details[i], details[rand() % (sizeof(details) / sizeof(details[0]))]);
    }
}

// Function to display the conspiracy theory
void display_theory(ConspiracyTheory theory) {
    printf("Conspiracy Theory: \n");
    printf("  - %s %s\n", theory.theory, theory.details[0]);
    for (int i = 1; i < MAX_DETAILS; ++i) {
        printf("  - %s\n", theory.details[i]);
    }
    printf("\n");
}

// Function to get user input for theory generation
void get_user_input_and_generate() {
    char buf[MAX_STRING_LENGTH];
    
    printf("Welcome to the Conspiracy Theory Generator!\n");
    printf("Press ENTER to generate a theory or type 'exit' to quit:\n");
    
    while (1) {
        fgets(buf, sizeof(buf), stdin);
        if (strncmp(buf, "exit", 4) == 0) {
            break;
        }
        
        ConspiracyTheory theory;
        generate_theory(&theory);
        display_theory(theory);
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator
    get_user_input_and_generate();
    
    return 0;
}