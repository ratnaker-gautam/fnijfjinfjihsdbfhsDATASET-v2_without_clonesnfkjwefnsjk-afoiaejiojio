//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10
#define MAX_NAME_LENGTH 30

// Array of fortune messages
const char* fortunes[MAX_FORTUNES] = {
    "You will find a hidden treasure in an unexpected place.",
    "A mysterious stranger will bring you good news.",
    "Change is coming, embrace it with open arms.",
    "Your kindness will shape the future for someone.",
    "The stars align favorably for your upcoming endeavors.",
    "A surprising opportunity awaits you; do not hesitate.",
    "You will encounter a unique challenge that will test your limits.",
    "A journey into the unknown will bring great joy.",
    "Believe in yourself; the universe conspires in your favor.",
    "An adventure of a lifetime is just around the corner."
};

void print_welcome_message() {
    printf("\n==============================\n");
    printf("       Welcome to the mystical\n");
    printf("         Automated Fortune Teller\n");
    printf("==============================\n");
    printf("Enter your name to receive your fortune!\n");
}

void get_user_name(char* name) {
    printf("Your name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0'; // Remove newline character
    }
}

void tell_fortune(const char* name) {
    int random_index = rand() % MAX_FORTUNES;
    printf("\nDear %s, your fortune is:\n", name);
    printf("\"%s\"\n", fortunes[random_index]);
}

void print_closing_message() {
    printf("\n==============================\n");
    printf("Thank you for using the Automated Fortune Teller!\n");
    printf("May your path be filled with wonders.\n");
    printf("==============================\n");
}

int main() {
    srand(time(NULL)); // Seed random number generator
    char name[MAX_NAME_LENGTH];

    print_welcome_message();
    get_user_name(name);
    tell_fortune(name);
    print_closing_message();

    return 0;
}