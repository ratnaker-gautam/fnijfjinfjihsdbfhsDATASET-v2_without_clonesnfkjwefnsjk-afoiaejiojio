//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_LENGTH 256

void loadFortunes(char fortunes[MAX_FORTUNES][MAX_LENGTH]) {
    const char* predefinedFortunes[MAX_FORTUNES] = {
        "You will find unexpected wealth soon!",
        "Love is lurking around the corner; be ready!",
        "A mysterious stranger will bring you news.",
        "Beware of the number 7 today!",
        "You will stumble upon an old friend.",
        "A great opportunity will knock, answer promptly!",
        "A shocking surprise is coming your way!",
        "An old habit will resurface; tackle it wisely.",
        "The truth will come out, prepare yourself!",
        "Change is imminent; embrace it for growth."
    };

    for (int i = 0; i < MAX_FORTUNES; i++) {
        strncpy(fortunes[i], predefinedFortunes[i], MAX_LENGTH);
    }
}

void printFortune(const char* fortune) {
    printf("✨✨✨✨✨✨✨✨✨✨✨✨✨✨✨✨✨✨✨\n");
    printf("Your Fortune: \n");
    printf("   %s\n", fortune);
    printf("✨✨✨✨✨✨✨✨✨✨✨✨✨✨✨✨✨✨✨\n");
}

void shockingEffect() {
    printf("\nThe fortune teller's crystal ball begins to shake...\n");
    printf("You feel the air getting colder...\n");
    printf("Suddenly, the lights flicker...\n");
    printf("A loud thunderclap echoes through the room!\n");
    sleep(2);
    printf("\n...and a voice from beyond whispers...\n");
}

int main() {
    char fortunes[MAX_FORTUNES][MAX_LENGTH];
    int randomIndex;

    // Seed the random number generator
    srand(time(NULL));

    // Load predefined fortunes
    loadFortunes(fortunes);

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Prepare yourself for a shocking revelation!\n\n");

    // Ask for the user to confirm their readiness
    printf("Are you ready to discover your fortune? (yes/no): ");
    char response[4];
    scanf("%3s", response);

    if (strcmp(response, "yes") == 0) {
        shockingEffect(); // Create a shocking atmosphere

        // Generate a random index
        randomIndex = rand() % MAX_FORTUNES;

        // Display the chosen fortune
        printFortune(fortunes[randomIndex]);
    } else {
        printf("\nThe fortune teller senses your hesitation...\n");
        printf("You might have dodged a bullet today!\n");
        printf("But fortune favors the bold! Come back when you're ready!\n");
    }

    printf("\nThank you for visiting the Automated Fortune Teller!\n");
    return 0;
}