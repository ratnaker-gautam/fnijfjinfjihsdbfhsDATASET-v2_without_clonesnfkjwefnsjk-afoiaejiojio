//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define NAME_LENGTH 50
#define RESPONSE_LENGTH 256

// Structure to hold our fortune teller data
typedef struct {
    char fortunes[MAX_FORTUNES][RESPONSE_LENGTH];
    int fortuneCount;
} FortuneTeller;

// Function prototypes
void initializeFortuneTeller(FortuneTeller *ft);
void getUserInput(char *name, int *age, char *color);
void displayFortune(const FortuneTeller *ft, const char *name);

int main() {
    FortuneTeller ft;
    char name[NAME_LENGTH];
    int age;
    char favoriteColor[NAME_LENGTH];

    initializeFortuneTeller(&ft);
    getUserInput(name, &age, favoriteColor);
    displayFortune(&ft, name);

    return 0;
}

// Initializes the fortune teller with predefined fortunes
void initializeFortuneTeller(FortuneTeller *ft) {
    strcpy(ft->fortunes[0], "You will find what you seek.");
    strcpy(ft->fortunes[1], "A new opportunity is around the corner.");
    strcpy(ft->fortunes[2], "Expect an unexpected gift.");
    strcpy(ft->fortunes[3], "Your efforts will soon pay off.");
    strcpy(ft->fortunes[4], "True love is just within reach.");
    strcpy(ft->fortunes[5], "Happiness will bring you success.");
    strcpy(ft->fortunes[6], "Your creativity will inspire others.");
    strcpy(ft->fortunes[7], "An old friend will re-enter your life.");
    strcpy(ft->fortunes[8], "Travel will broaden your horizons.");
    strcpy(ft->fortunes[9], "Embrace change; it is coming.");

    ft->fortuneCount = MAX_FORTUNES;
}

// Prompts user for their name, age, and favorite color
void getUserInput(char *name, int *age, char *color) {
    printf("Welcome to the Automated Fortune Teller!\n");

    printf("Please enter your name: ");
    fgets(name, NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0;  // Remove the newline character

    printf("How old are you? ");
    scanf("%d", age);
    getchar();  // Consume the leftover newline character

    printf("What is your favorite color? ");
    fgets(color, NAME_LENGTH, stdin);
    color[strcspn(color, "\n")] = 0;  // Remove the newline character
}

// Displays a random fortune to the user based on their input
void displayFortune(const FortuneTeller *ft, const char *name) {
    srand(time(NULL));  // Seed the random number generator
    int randomIndex = rand() % ft->fortuneCount;

    printf("\nHello %s! Here is your fortune:\n", name);
    printf("\"%s\"\n", ft->fortunes[randomIndex]);
    
    // Additional message based on age and favorite color
    printf("Based on your age, we believe life is full of surprises!\n");
    printf("And since your favorite color is so vibrant, good fortune is definitely in your future!\n");
    
    printf("Thank you for using the Automated Fortune Teller. Have a magical day!\n");
}