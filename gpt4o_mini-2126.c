//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 8
#define MAX_NAME_LENGTH 50

void displayGreeting();
void displayFortune(const char *name);
void getUserInput(char *name);
void clearInputBuffer();

int main() {
    char name[MAX_NAME_LENGTH];

    // Seed random number generator with current time
    srand(time(NULL));

    displayGreeting();
    getUserInput(name);
    displayFortune(name);

    return 0;
}

void displayGreeting() {
    printf("==================================\n");
    printf("         Welcome to Fortune       \n");
    printf("         Teller Program           \n");
    printf("==================================\n");
    printf("Please provide your name for a fortune reading.\n");
}

void getUserInput(char *name) {
    printf("Enter your name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    
    // Remove newline character if present
    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }

    if (strlen(name) == 0) {
        printf("You didn't enter a name! Defaulting to 'Traveler'.\n");
        snprintf(name, MAX_NAME_LENGTH, "Traveler");
    }
}

void displayFortune(const char *name) {
    const char *fortunes[MAX_FORTUNES] = {
        "You will find great success in your endeavors today.",
        "A surprise encounter will lead to an unexpected opportunity.",
        "Your creativity will shine brightly this week!",
        "Patience is a virtue; great things come to those who wait.",
        "Traveling will bring you a wealth of knowledge.",
        "A new friend will help you on your journey.",
        "Fortune favors the bold; take the leap!",
        "Happiness is right around the corner; stay optimistic."
    };

    // Choose a random fortune
    int randomIndex = rand() % MAX_FORTUNES;
    
    printf("\n%s, your fortune is:\n", name);
    printf("\"%s\"\n", fortunes[randomIndex]);

    // Inspiration for future
    printf("Keep this fortune close to your heart, and remember: \n");
    printf("Every day is a new chance to create your destiny!\n");
    printf("==================================\n");
}