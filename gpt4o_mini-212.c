//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

void introduction() {
    printf("Welcome to the Enchanted Forest!\n");
    printf("You find yourself at the edge of a mysterious forest.\n");
    printf("Legends speak of treasures hidden deep within,\n");
    printf("but also dangers that lurk in the shadows.\n\n");
}

void show_choices() {
    printf("You can GO [north, south, east, west] into the forest,\n");
    printf("or you may TYPE 'exit' to leave this adventure.\n");
}

void north_path() {
    printf("\nYou venture north and encounter a wise old owl.\n");
    printf("The owl offers you two choices.\n");
    printf("1. Ask for a riddle.\n");
    printf("2. Try to capture it.\n");
    
    char choice[MAX_INPUT];
    printf("What do you want to do? (Enter 1 or 2): ");
    fgets(choice, MAX_INPUT, stdin);
    
    if (strcmp(choice, "1\n") == 0) {
        printf("\nThe owl asks: 'What has keys but can't open locks?' \n");
        printf("What is your answer? ");
        char answer[MAX_INPUT];
        fgets(answer, MAX_INPUT, stdin);
        
        if (strcmp(answer, "piano\n") == 0) {
            printf("Correct! The owl rewards you with a magical feather.\n");
        } else {
            printf("Incorrect! The owl flies away, leaving you with nothing.\n");
        }
    } else if (strcmp(choice, "2\n") == 0) {
        printf("\nThe owl hoots loudly and flies off into the night.\n");
        printf("You've lost your chance to interact with it.\n");
    } else {
        printf("Invalid choice! The owl shakes its head in disapproval.\n");
    }
}

void south_path() {
    printf("\nYou walk south and stumble upon a tranquil lake.\n");
    printf("The water looks inviting, but something shimmering catches your eye.\n");
    printf("Do you want to SWIM or INVESTIGATE?\n");

    char choice[MAX_INPUT];
    printf("What do you want to do? (Enter 'swim' or 'investigate'): ");
    fgets(choice, MAX_INPUT, stdin);
    
    if (strcmp(choice, "swim\n") == 0) {
        printf("\nYou dive into the lake and feel a sense of calm wash over you.\n");
        printf("You discover an underwater cavern! You find a treasure chest.\n");
    } else if (strcmp(choice, "investigate\n") == 0) {
        printf("\nYou carefully approach the shimmering object.\n");
        printf("It's a beautiful gemstone worth a fortune!\n");
    } else {
        printf("Invalid choice! The water ripples as you hesitate.\n");
    }
}

void east_path() {
    printf("\nYou head east and find a clearing filled with beautiful flowers.\n");
    printf("However, beware! There are also bees buzzing around.\n");
    printf("Do you want to PICK a flower or AVOID the bees?\n");

    char choice[MAX_INPUT];
    printf("What will you do? (Enter 'pick' or 'avoid'): ");
    fgets(choice, MAX_INPUT, stdin);
    
    if (strcmp(choice, "pick\n") == 0) {
        printf("\nYou bravely pick a flower, but the bees swarm around you!\n");
        printf("You're stung, but you now possess a rare flower! Ouch!\n");
    } else if (strcmp(choice, "avoid\n") == 0) {
        printf("\nYou wisely avoid the bees and continue your journey.\n");
    } else {
        printf("That's not a valid option! The bees hover curiously.\n");
    }
}

void west_path() {
    printf("\nHeading west, you encounter an abandoned cabin.\n");
    printf("The door is slightly ajar, and you hear strange noises inside.\n");
    printf("Do you want to ENTER or LEAVE?\n");

    char choice[MAX_INPUT];
    printf("What do you want to do? (Enter 'enter' or 'leave'): ");
    fgets(choice, MAX_INPUT, stdin);
    
    if (strcmp(choice, "enter\n") == 0) {
        printf("\nYou step inside and find an old man brewing a potion.\n");
        printf("He offers you a choice of potions: Heal or Strength.\n");
        char potion[MAX_INPUT];
        printf("Which potion do you choose? (Heal or Strength): ");
        fgets(potion, MAX_INPUT, stdin);
        
        if (strcmp(potion, "Heal\n") == 0) {
            printf("You feel a warm glow as your wounds heal. You're restored!\n");
        } else if (strcmp(potion, "Strength\n") == 0) {
            printf("You feel empowered! You can now lift heavy objects!\n");
        } else {
            printf("The old man shakes his head. That's not an option.\n");
        }
    } else if (strcmp(choice, "leave\n") == 0) {
        printf("\nYou decide the cabin isn't safe. Smart choice!\n");
    } else {
        printf("Invalid choice! The noises grow louder.\n");
    }
}

int main() {
    introduction();
    
    while (1) {
        show_choices();
        
        char choice[MAX_INPUT];
        printf("\nChoose your direction: ");
        fgets(choice, MAX_INPUT, stdin);
        
        if (strcmp(choice, "north\n") == 0) {
            north_path();
        } else if (strcmp(choice, "south\n") == 0) {
            south_path();
        } else if (strcmp(choice, "east\n") == 0) {
            east_path();
        } else if (strcmp(choice, "west\n") == 0) {
            west_path();
        } else if (strcmp(choice, "exit\n") == 0) {
            printf("Thank you for playing! You return home safely.\n");
            break;
        } else {
            printf("That's not a valid choice! Try again.\n");
        }
    }
    
    return 0;
}