//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CHOICES 5
#define MAX_PARTNERS 3

typedef struct Partner {
    char name[30];
    char qualities[MAX_CHOICES][30];
} Partner;

void initializePartners(Partner partners[]) {
    strcpy(partners[0].name, "Juliet");
    strcpy(partners[0].qualities[0], "Compassionate");
    strcpy(partners[0].qualities[1], "Adventurous");
    strcpy(partners[0].qualities[2], "Intelligent");
    strcpy(partners[0].qualities[3], "Witty");
    strcpy(partners[0].qualities[4], "Romantic");

    strcpy(partners[1].name, "Orlando");
    strcpy(partners[1].qualities[0], "Bold");
    strcpy(partners[1].qualities[1], "Charming");
    strcpy(partners[1].qualities[2], "Empathetic");
    strcpy(partners[1].qualities[3], "Artistic");
    strcpy(partners[1].qualities[4], "Loyal");

    strcpy(partners[2].name, "Cassandra");
    strcpy(partners[2].qualities[0], "Supportive");
    strcpy(partners[2].qualities[1], "Thoughtful");
    strcpy(partners[2].qualities[2], "Passionate");
    strcpy(partners[2].qualities[3], "Playful");
    strcpy(partners[2].qualities[4], "Honest");
}

int main() {
    Partner partners[MAX_PARTNERS];
    char chosenQualities[MAX_CHOICES][30];
    int score = 0;
    int i, j;

    srand(time(NULL)); // Seed for random choice
    initializePartners(partners);

    printf("Welcome to the Couple Match Game! A romantic adventure awaits.\n\n");
    printf("Let's discover what qualities matter to you in a partner.\n");
    printf("Please choose your top 3 qualities from the following options:\n");
    
    for(i = 0; i < MAX_CHOICES; i++) {
        printf("%d. %s\n", i + 1, partners[0].qualities[i]);
    }

    for(i = 0; i < 3; i++) {
        int choice;
        printf("Choose quality %d (1-%d): ", i + 1, MAX_CHOICES);
        scanf("%d", &choice);
        if (choice < 1 || choice > MAX_CHOICES) {
            printf("Invalid choice! Please select again.\n");
            i--; // Decrement i to allow for re-choice of quality
            continue;
        }
        strcpy(chosenQualities[i], partners[0].qualities[choice - 1]);
    }

    printf("\nYou have chosen these qualities:\n");
    for(i = 0; i < 3; i++) {
        printf("- %s\n", chosenQualities[i]);
    }

    printf("\nNow let's see which partner you are romantically aligned with!\n\n");

    for(i = 0; i < MAX_PARTNERS; i++) {
        for(j = 0; j < 3; j++) {
            if (strcmp(partners[i].qualities[j], chosenQualities[j]) == 0) {
                score++;
            }
        }
        if (score >= 2) {
            printf("You would make a great couple with %s! 💖\n", partners[i].name);
        }
        score = 0; // Reset score for the next partner comparison
    }

    printf("Thank you for playing the Couple Match Game! May love bloom in your heart! 🌹\n");
    return 0;
}