//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function declarations
void printIntroduction();
void navigateForest();
void encounterCreature();
void findTreasure();
void displayChoices();

int main() {
    printIntroduction();
    navigateForest();
    return 0;
}

void printIntroduction() {
    printf("Welcome to the Tranquil Forest Adventure!\n");
    printf("In this calm journey, you will explore the enchanting woods,\n");
    printf("meet various creatures, and uncover hidden treasures.\n\n");
    printf("Press Enter to start your adventure...\n");
    getchar(); // Wait for user input
}

void navigateForest() {
    char choice[10];
    printf("You find yourself at the edge of a lush forest.\n");
    printf("Do you wish to enter the forest? (yes/no)\n");
    
    while (1) {
        printf("> ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0; // Remove the newline character

        if (strcmp(choice, "yes") == 0) {
            printf("The gentle rustling of leaves calms your mind as you step inside...\n");
            encounterCreature();
            break; 
        } else if (strcmp(choice, "no") == 0) {
            printf("You decided to wander elsewhere, perhaps next time...\n");
            exit(0);
        } else {
            printf("Please answer with 'yes' or 'no'.\n");
        }
    }
}

void encounterCreature() {
    char choice[10];
    printf("As you stroll deeper, you encounter a serene deer.\n");
    printf("Do you wish to observe it or continue walking? (observe/walk)\n");
    
    while (1) {
        printf("> ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0; // Remove the newline character
        
        if (strcmp(choice, "observe") == 0) {
            printf("You take a moment to enjoy the beauty of the deer.\n");
            printf("It seems unbothered and peacefully continues to graze.\n");
            findTreasure();
            break; 
        } else if (strcmp(choice, "walk") == 0) {
            printf("You choose to walk on, leaving the deer to its peaceful munching.\n");
            findTreasure();
            break; 
        } else {
            printf("Please answer with 'observe' or 'walk'.\n");
        }
    }
}

void findTreasure() {
    char choice[10];
    printf("Further along, you notice shimmering light coming through the bushes.\n");
    printf("Do you want to investigate the light? (yes/no)\n");
    
    while (1) {
        printf("> ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0; // Remove the newline character
        
        if (strcmp(choice, "yes") == 0) {
            printf("You cautiously approach and discover a hidden treasure chest!\n");
            printf("It is adorned with intricate carvings and seems to hum with energy...\n");
            printf("Do you wish to open it? (yes/no)\n");
            
            while (1) {
                printf("> ");
                fgets(choice, sizeof(choice), stdin);
                choice[strcspn(choice, "\n")] = 0; // Remove the newline character
                
                if (strcmp(choice, "yes") == 0) {
                    printf("Inside, you find a beautiful crystal, gently glowing in your hands.\n");
                    printf("You feel a sense of peace and joy wash over you as you hold it.\n");
                    printf("Congratulations on completing this tranquil adventure!\n");
                    exit(0);
                } else if (strcmp(choice, "no") == 0) {
                    printf("You choose to leave the chest undisturbed, respecting its mystery.\n");
                    printf("The forest feels alive around you as you take in the nature's beauty.\n");
                    exit(0);
                } else {
                    printf("Please answer with 'yes' or 'no'.\n");
                }
            }
            break; 
        } else if (strcmp(choice, "no") == 0) {
            printf("You decide to continue walking without investigating the light.\n");
            printf("The beauty of the forest unfolds around you.\n");
            exit(0);
        } else {
            printf("Please answer with 'yes' or 'no'.\n");
        }
    }
}