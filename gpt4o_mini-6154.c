//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

const char *fortunes[MAX_FORTUNES] = {
    "You will find great happiness in unexpected places.",
    "A new opportunity will soon present itself.",
    "You will meet someone special this week.",
    "Your creativity will lead you to success.",
    "A financial surprise is coming your way.",
    "You will overcome a great challenge.",
    "An old friend will reconnect with you.",
    "Traveling will bring you joy and excitement.",
    "You will gain clarity on a difficult decision.",
    "A strange encounter will change your perspective."
};

void display_welcome_message() {
    printf("****************************************\n");
    printf("*        Welcome to the Fortune        *\n");
    printf("*              Teller App              *\n");
    printf("****************************************\n");
    printf("Ask a question, and I will reveal your fate!\n");
}

void clear_screen() {
    // Clear the console screen
    printf("\033[H\033[J");
}

void pause(int seconds) {
    // Pause for a given number of seconds
    for (int i = seconds; i > 0; i--) {
        printf("Thinking... %d\r", i);
        fflush(stdout);
        sleep(1);
    }
}

void display_fortune() {
    // Generate and display a random fortune
    srand(time(NULL)); // Seed the random number generator
    int index = rand() % MAX_FORTUNES;
    printf("Your fortune: %s\n", fortunes[index]);
}

void ask_for_question() {
    char question[256];

    printf("Please enter your question: ");
    fgets(question, sizeof(question), stdin);
    // Remove newline character from the string
    question[strcspn(question, "\n")] = 0;

    printf("You asked: \"%s\"\n", question);
}

void thank_user() {
    printf("Thank you for visiting the Fortune Teller App.\n");
    printf("May your future be bright!\n");
}

int main() {
    clear_screen();
    display_welcome_message();
    ask_for_question();

    pause(3); // Think for a few seconds
    display_fortune();
    
    thank_user();

    return 0;
}