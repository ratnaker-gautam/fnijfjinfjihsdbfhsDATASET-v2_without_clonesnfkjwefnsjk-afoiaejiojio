//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void introduction() {
    printf("Welcome to the Enchanted Forest Adventure!\n");
    printf("You find yourself lost in a mystical forest filled with danger and wonder.\n");
    printf("Your goal is to find the Ancient Tree of Wisdom and uncover its secrets.\n");
    printf("Beware of the creatures that lurk in the shadows and the paths that lead to peril.\n\n");
}

void waitForUserInput() {
    printf("\nPress Enter to continue...\n");
    while(getchar() != '\n'); // Wait for user to press Enter
}

void forestPath() {
    printf("You are standing at a crossroad in the forest.\n");
    printf("There are three paths you can take:\n");
    printf("1. The left path, dark and eerie.\n");
    printf("2. The right path, bright and filled with flowers.\n");
    printf("3. The straight path, shrouded in mist.\n");
    printf("Which path will you take? (1/2/3): ");
}

void leftPath() {
    printf("You chose the left path. The air grows colder...\n");
    printf("Suddenly, a ferocious wolf appears!\n");
    printf("1. Fight the wolf\n");
    printf("2. Attempt to flee\n");
    printf("What do you do? (1/2): ");
}

void rightPath() {
    printf("You chose the right path. The flowers are enchanting...\n");
    printf("But beware! A swarm of mischievous bees approaches!\n");
    printf("1. Try to negotiate with the bees\n");
    printf("2. Run back to the crossroad\n");
    printf("What do you do? (1/2): ");
}

void straightPath() {
    printf("You chose the straight path. The mist thickens...\n");
    printf("You find an ancient, glowing stone on the ground.\n");
    printf("1. Touch the stone\n");
    printf("2. Leave it alone and turn back\n");
    printf("What do you do? (1/2): ");
}

void battleWolf() {
    printf("You bravely confront the wolf!\n");
    printf("You draw your sword and prepare for battle...\n");
    srand(time(0));
    if (rand() % 2 == 0) {
        printf("You defeated the wolf! It retreats into the shadows.\n");
        printf("You can now continue deeper into the forest.\n");
    } else {
        printf("The wolf overpowers you. You have met your end.\n");
        exit(0);
    }
}

void negotiateWithBees() {
    printf("You calmly speak to the bees, offering them some nectar you collected.\n");
    printf("They are pleased and allow you to pass untouched.\n");
    printf("You gain a special charm that protects you from harm.\n");
}

void touchStone() {
    printf("As you touch the stone, a vision appears...\n");
    printf("The Ancient Tree of Wisdom reveals itself to you!\n");
    printf("You gain knowledge of the forest and the path you must take.\n");
}

int main() {
    char choice[10];
    introduction();
    waitForUserInput();

    forestPath();
    fgets(choice, sizeof(choice), stdin);
    
    if (strcmp(choice, "1\n") == 0) {
        leftPath();
        fgets(choice, sizeof(choice), stdin);
        if (strcmp(choice, "1\n") == 0) {
            battleWolf();
        } else {
            printf("You flee back to the crossroad, but the wolf follows!\n");
            printf("You manage to escape and return.\n");
        }
    } else if (strcmp(choice, "2\n") == 0) {
        rightPath();
        fgets(choice, sizeof(choice), stdin);
        if (strcmp(choice, "1\n") == 0) {
            negotiateWithBees();
        } else {
            printf("You retreat to the crossroad and prepare for your next move.\n");
        }
    } else if (strcmp(choice, "3\n") == 0) {
        straightPath();
        fgets(choice, sizeof(choice), stdin);
        if (strcmp(choice, "1\n") == 0) {
            touchStone();
        } else {
            printf("You wisely decide to leave the stone and return to safety.\n");
        }
    } else {
        printf("Invalid choice! Please restart the game.\n");
    }

    printf("Thank you for playing the Enchanted Forest Adventure!\n");
    return 0;
}