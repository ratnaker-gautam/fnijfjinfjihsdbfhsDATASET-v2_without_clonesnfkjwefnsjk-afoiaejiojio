//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FORTUNE_COUNT 5

void get_user_input(char *input, int length) {
    fgets(input, length, stdin);
    // Remove the newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
}

void ask_questions() {
    char name[50];
    char path[100];
    char goal[100];

    // Introductory message
    printf("Greetings, seeker of wisdom! What is your name? ");
    get_user_input(name, sizeof(name));

    printf("Welcome, %s! To gain insight into your future, first, please answer a few introspective questions.\n", name);
    
    printf("What path do you wish to pursue in life? ");
    get_user_input(path, sizeof(path));

    printf("What is your biggest goal at the moment? ");
    get_user_input(goal, sizeof(goal));

    printf("\nThank you for sharing, %s. Let us gaze into the crystal ball...\n\n", name);
}

void print_fortune(const char *fortune) {
    printf("Your fortune is: '%s'\n", fortune);
    printf("Reflect on this and make it your guiding star.\n");
}

void generate_fortune() {
    const char *fortunes[FORTUNE_COUNT] = {
        "Adventure awaits you just beyond the horizon.",
        "A friend will show you the way to happiness.",
        "Success is on its way; be patient and persistent.",
        "Your future is bright; keep a positive mindset.",
        "Opportunities will knock; be ready to answer."
    };

    // Seed random number generator and generate a random index
    srand(time(NULL));
    int random_index = rand() % FORTUNE_COUNT;

    print_fortune(fortunes[random_index]);
}

int main() {
    ask_questions();
    generate_fortune();

    printf("\nRemember, the future is not set in stone. Your actions today shape your tomorrow.\n");
    printf("Thank you for visiting the automated fortune teller. Have a great day ahead!\n");
    
    return 0;
}