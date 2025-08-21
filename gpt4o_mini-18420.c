//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_INPUT 100
#define PROMPT_MSG "What question do you seek the answer to? (Type 'exit' to quit)"

// The fortunes database
const char *fortunes[MAX_FORTUNES] = {
    "The neon lights will illuminate your path, but beware of shadows.",
    "A stranger will offer you a deal you cannot refuse, but trust only your instinct.",
    "In the heart of the city, a digital whisper will guide you.",
    "The codes of fate are being rewritten; be prepared for the unexpected.",
    "Your past mistakes will become a roadmap to your futuristic glory.",
    "Rain falls not on the just, but on the cybernetic; embrace the chaos.",
    "You will find an ally in the most unlikely of places, hidden behind layers of code.",
    "The corporate drones may watch you, but your spirit is free.",
    "Neon dreams do come with a price; make sure you’re ready to pay.",
    "Some secrets are worth hacking into; the truth shall be your weapon."
};

void display_intro() {
    printf("\n");
    printf("************************************\n");
    printf("*      Cyberpunk Fortune Teller     *\n");
    printf("************************************\n");
    printf("\n");
    printf("Welcome, seeker of truths and lies amidst the neon glow.\n");
    printf("As the city hums with the heartbeat of machines,\n");
    printf("your minds' questions await the wisdom of the digital oracles.\n");
    printf("\n");
}

const char* get_random_fortune() {
    return fortunes[rand() % MAX_FORTUNES];
}

void fortune_teller() {
    char user_input[MAX_INPUT];

    while (1) {
        printf("%s\n", PROMPT_MSG);
        fgets(user_input, sizeof(user_input), stdin);
        
        // Remove trailing newline
        size_t len = strlen(user_input);
        if (len > 0 && user_input[len - 1] == '\n') {
            user_input[len - 1] = '\0';
        }

        // Exit condition
        if (strcmp(user_input, "exit") == 0) {
            printf("The city misses you already, seeker. Until we meet again...\n");
            break;
        }

        // Generate and display a fortune
        printf("Your future is... %s\n", get_random_fortune());
    }
}

int main() {
    // Seed for random number generation
    srand(time(NULL));

    // Displaying introduction and running fortune teller
    display_intro();
    fortune_teller();

    return 0;
}