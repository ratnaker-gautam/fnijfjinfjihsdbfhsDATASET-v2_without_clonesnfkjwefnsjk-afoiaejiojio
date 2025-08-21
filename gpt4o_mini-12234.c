//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_welcome() {
    printf("*********************************\n");
    printf("*       Welcome to               *\n");
    printf("*    The Grateful Fortune Teller *\n");
    printf("*********************************\n");
    printf("Your journey to discover the unknown begins here!\n\n");
}

void collect_user_name(char *name) {
    printf("Please enter your name: ");
    fgets(name, 50, stdin);
    // Removing the trailing newline character
    name[strcspn(name, "\n")] = 0;
}

void generate_fortune(char *fortune) {
    const char *fortunes[] = {
        "You will come across a great opportunity soon.",
        "A new adventure will bring you joy.",
        "Expect unexpected blessings in your life.",
        "Your hard work will soon pay off.",
        "Someone will reveal true feelings for you.",
        "A delightful surprise is just around the corner.",
        "Be open to change; it will guide you to bliss.",
        "Your kindness will be returned to you in multiples."
    };

    // Generate a random index
    int index = rand() % (sizeof(fortunes) / sizeof(fortunes[0]));
    sprintf(fortune, "%s", fortunes[index]);
}

void display_fortune(const char *name, const char *fortune) {
    printf("\nDear %s,\n", name);
    printf("Your fortune is: \n");
    printf("\"%s\"\n", fortune);
    printf("May you embrace it with an open heart!\n\n");
}

void print_goodbye() {
    printf("*********************************\n");
    printf("*       Thank You for           *\n");
    printf("*   Visiting the Fortune Teller  *\n");
    printf("*********************************\n");
    printf("Have a marvelous day ahead, full of gratitude!\n");
}

int main() {
    char name[50];
    char fortune[256];

    // Seed the random number generator
    srand(time(NULL));

    print_welcome();
    collect_user_name(name);
    generate_fortune(fortune);
    display_fortune(name, fortune);
    print_goodbye();

    return 0;
}