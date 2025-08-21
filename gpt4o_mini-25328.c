//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_THEORIES 10
#define MAX_STATEMENTS 5
#define MAX_LENGTH 256

const char *subjects[MAX_THEORIES] = {
    "aliens",
    "government",
    "big corporations",
    "disease control agencies",
    "the media",
    "technology companies",
    "secret societies",
    "the banking system",
    "pharmaceutical companies",
    "climate scientists"
};

const char *actions[MAX_STATEMENTS] = {
    "manipulating the weather",
    "hiding evidence of extraterrestrial life",
    "controlling the population via misinformation",
    "suppressing free energy technologies",
    "faking major historical events"
};

const char *methods[MAX_STATEMENTS] = {
    "through coded messages",
    "using advanced technology to alter perceptions",
    "by creating elaborate distractions in plain sight",
    "in collusion with global media",
    "by implanting false memories in the minds of citizens"
};

const char *effects[MAX_STATEMENTS] = {
    "in order to maintain control over society",
    "to profit from the chaos they create",
    "to distract us from their real intentions",
    "to create a world that benefits a select few",
    "to ensure their version of reality remains unchallenged"
};

void random_conspiracy_theory(char *theory) {
    int subject_index = rand() % MAX_THEORIES;
    int action_index = rand() % MAX_STATEMENTS;
    int method_index = rand() % MAX_STATEMENTS;
    int effect_index = rand() % MAX_STATEMENTS;

    snprintf(theory, MAX_LENGTH, "It is believed that %s are %s %s %s.",
             subjects[subject_index],
             actions[action_index],
             methods[method_index],
             effects[effect_index]);
}

void display_menu() {
    printf("====================================\n");
    printf("  Random Conspiracy Theory Generator \n");
    printf("====================================\n");
    printf("Press Enter to generate a new theory.\n");
    printf("Type 'exit' to quit.\n");
    printf("====================================\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char theory[MAX_LENGTH];
    char input[10];

    display_menu();

    while (1) {
        // Wait for user input
        printf("Input: ");
        fgets(input, sizeof(input), stdin);
        // Remove trailing newline
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Stay alert!\n");
            break;
        }

        // Generate and display a random conspiracy theory
        random_conspiracy_theory(theory);
        printf("Here’s a conspiracy theory for you: \n");
        printf("%s\n\n", theory);
    }

    return 0;
}