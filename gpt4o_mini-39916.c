//GPT-4o-mini DATASET v1.0 Category: Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_OPTIONS 4
#define MAX_LENGTH 100

typedef struct {
    char description[MAX_LENGTH];
    void (*action)();
} Option;

typedef struct {
    char narrative[MAX_LENGTH];
    Option options[MAX_OPTIONS];
} Scene;

void scene1Option1() {
    printf("You leap into the portal and feel time unraveling around you... You are now in a different dimension!\n");
    //... more codes can be added
}

void scene1Option2() {
    printf("You decide to close your eyes and meditate. Suddenly, you find yourself in another reality.\n");
    //... more codes can be added
}

void scene2Option1() {
    printf("You chose to converse with the timekeeper. He grants you a wish!\n");
    //... more codes can be added
}

void scene2Option2() {
    printf("You take a detour to explore the paradox garden.\n");
    //... more codes can be added
}

void displayScene(Scene *scene) {
    printf("%s\n", scene->narrative);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        if (strlen(scene->options[i].description) > 0) {
            printf("%d. %s\n", i + 1, scene->options[i].description);
        }
    }
}

int getChoice() {
    int choice;
    printf("Choose an option (1-%d): ", MAX_OPTIONS);
    scanf("%d", &choice);
    return choice - 1;  // To convert to 0-based index
}

void playGame() {
    int continueGame = 1;
    Scene scenes[2];

    // Scene 1
    strcpy(scenes[0].narrative, "You walk into an ancient temple and discover a portal pulsating with energy.");
    strcpy(scenes[0].options[0].description, "Jump into the portal");
    scenes[0].options[0].action = scene1Option1;
    strcpy(scenes[0].options[1].description, "Meditate and close your eyes");
    scenes[0].options[1].action = scene1Option2;

    // Scene 2
    strcpy(scenes[1].narrative, "You entered the realm of the timekeepers where time flows differently.");
    strcpy(scenes[1].options[0].description, "Ask the timekeeper for a wish");
    scenes[1].options[0].action = scene2Option1;
    strcpy(scenes[1].options[1].description, "Explore the paradox garden");
    scenes[1].options[1].action = scene2Option2;

    int currentScene = 0;

    // Game Loop
    while (continueGame) {
        displayScene(&scenes[currentScene]);
        int choice = getChoice();

        // Ensure choice is valid
        if (choice >= 0 && choice < MAX_OPTIONS && strlen(scenes[currentScene].options[choice].description) > 0) {
            scenes[currentScene].options[choice].action();
            currentScene = (currentScene + 1) % 2;  // Switch between scenes
        } else {
            printf("Invalid choice. Please try again.\n");
        }

        char cont[MAX_LENGTH];
        printf("Continue exploring? (yes/no): ");
        scanf("%s", cont);
        if (strcmp(cont, "no") == 0) {
            continueGame = 0;
        }
    }
    printf("Thank you for playing! Your journey through time concludes.\n");
}

int main() {
    srand(time(NULL));  // Initialize random seed
    printf("Welcome to Time Traveler: A Mind-Bending Adventure!\n");
    playGame();
    return 0;
}