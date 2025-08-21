//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

// Function prototypes
void display_intro();
void display_fortunes(char fortunes[][256]);
int get_random_fortune_index();
void get_user_name(char *name, int max_length);
void tell_fortune(char *name, char fortunes[][256]);

int main() {
    // Seed the random number generator
    srand(time(NULL));

    char fortunes[MAX_FORTUNES][256] = {
        "You will find great success in your professional life.",
        "A thrilling time is in your near future.",
        "You will meet someone special soon.",
        "An unexpected event will bring you joy.",
        "Your talents will be recognized and suitably rewarded.",
        "Happiness will come your way from an unknown source.",
        "You will make a new acquaintance in an unexpected place.",
        "A financial opportunity will present itself.",
        "You will achieve a long-held dream.",
        "Embrace the changes coming your way."
    };

    char user_name[50];

    display_intro();
    get_user_name(user_name, sizeof(user_name));
    tell_fortune(user_name, fortunes);

    return 0;
}

void display_intro() {
    printf("=================================\n");
    printf("        Welcome to the Fortune Teller!\n");
    printf("         Discover your fate today!\n");
    printf("=================================\n");
}

void get_user_name(char *name, int max_length) {
    printf("Please enter your name: ");
    fgets(name, max_length, stdin);
    
    // Remove newline character if it exists
    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }
}

void tell_fortune(char *name, char fortunes[][256]) {
    int index = get_random_fortune_index();
    printf("\nHey %s! Here is your fortune:\n", name);
    printf("'%s'\n", fortunes[index]);
}

int get_random_fortune_index() {
    return rand() % MAX_FORTUNES;
}