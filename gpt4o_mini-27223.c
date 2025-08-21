//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void introduction();
void forest();
void choose_path();
void encounter_witch();
void encounter_troll();
void victory();
void defeat();

int main() {
    introduction();
    forest();
    return 0;
}

void introduction() {
    printf("Welcome to the Enchanted Forest Adventure!\n");
    printf("In this game, you will explore the magical forest, meet creatures,\n");
    printf("and make decisions that will determine your fate.\n");
    printf("Good luck, brave adventurer!\n\n");
}

void forest() {
    printf("You find yourself at the edge of a dark, enchanted forest.\n");
    printf("Do you want to enter the forest? (yes/no): ");
    
    char choice[4];
    scanf("%3s", choice);
    
    if (strcasecmp(choice, "yes") == 0) {
        printf("You step into the forest, the trees whispering ancient secrets...\n");
        choose_path();
    } else {
        printf("You decide not to enter the forest, opting for safety instead.\n");
        printf("Your adventure ends here. Goodbye!\n");
    }
}

void choose_path() {
    printf("Do you want to go left or right? (left/right): ");
    
    char path[6];
    scanf("%5s", path);
    
    if (strcasecmp(path, "left") == 0) {
        encounter_witch();
    } else if (strcasecmp(path, "right") == 0) {
        encounter_troll();
    } else {
        printf("That's not a valid choice! The forest fades away...\n");
        exit(0);
    }
}

void encounter_witch() {
    printf("You encounter a mystical witch!\n");
    printf("She offers you a powerful spell for a price. Do you accept? (yes/no): ");
    
    char decision[4];
    scanf("%3s", decision);
    
    if (strcasecmp(decision, "yes") == 0) {
        printf("You accepted the witch's deal and gained a powerful spell!\n");
        victory();
    } else {
        printf("You refused the witch's offer and she vanishes in anger.\n");
        defeat();
    }
}

void encounter_troll() {
    printf("A fierce troll blocks your path!\n");
    printf("Do you wish to fight him or flee? (fight/flee): ");
    
    char action[6];
    scanf("%5s", action);
    
    if (strcasecmp(action, "fight") == 0) {
        printf("You bravely engage the troll in battle!\n");
        srand(time(0));
        int outcome = rand() % 2; // Randomly decide win or lose
        
        if (outcome == 0) {
            victory();
        } else {
            defeat();
        }
    } else if (strcasecmp(action, "flee") == 0) {
        printf("You fled successfully, but the troll will remember you!\n");
        encounter_witch(); // encounter the witch again
    } else {
        printf("That's not a valid action! The forest shrouds you in darkness...\n");
        exit(0);
    }
}

void victory() {
    printf("Congratulations! You have emerged victorious!\n");
    printf("With your newfound powers (or skills), you begin to carve out your destiny in the enchanted realms.\n");
    printf("Thank you for playing!\n");
    exit(0);
}

void defeat() {
    printf("Oh no! Your adventure has come to an unfortunate end.\n");
    printf("The creatures of the forest have taken you and your story remains untold.\n");
    printf("Thank you for trying your luck!\n");
    exit(0);
}