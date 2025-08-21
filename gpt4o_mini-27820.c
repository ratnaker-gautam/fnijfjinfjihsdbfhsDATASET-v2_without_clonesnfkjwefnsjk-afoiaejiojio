//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void introduction() {
    printf("Welcome to the Haunted House Simulator!\n");
    printf("You have entered a dark and spooky house.\n");
    printf("What will you do next?\n\n");
}

void hallwayChoice() {
    int choice;

    printf("You find yourself in a dimly lit hallway.\n");
    printf("Do you want to:\n");
    printf("1. Go left into the kitchen\n");
    printf("2. Go right into the living room\n");
    printf("3. Go upstairs\n");
    printf("Enter your choice (1-3): ");
    scanf("%d", &choice);
    
    switch (choice) {
        case 1:
            kitchen();
            break;
        case 2:
            livingRoom();
            break;
        case 3:
            upstairs();
            break;
        default:
            printf("Invalid choice! The ghosts are getting restless...\n");
            hallwayChoice();
    }
}

void kitchen() {
    printf("\nYou enter the kitchen.\n");
    printf("The smell of rotten food fills the air.\n");
    printf("Do you want to:\n");
    printf("1. Search the refrigerator\n");
    printf("2. Leave the kitchen\n");
    printf("Enter your choice (1-2): ");
    
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        printf("You find a ghostly apparition hiding in the refrigerator!\n");
        printf("The ghost scares you out of the kitchen!\n");
        hallwayChoice();
    } else {
        hallwayChoice();
    }
}

void livingRoom() {
    printf("\nYou enter the living room.\n");
    printf("The room is filled with old furniture and cobwebs.\n");
    printf("Do you want to:\n");
    printf("1. Sit on the couch\n");
    printf("2. Examine the fireplace\n");
    printf("3. Leave the living room\n");
    printf("Enter your choice (1-3): ");
    
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        printf("You sit on the couch and it suddenly sinks!\n");
        printf("A ghost appears and pulls you into the couch!\n");
        printf("Game Over!\n");
    } else if (choice == 2) {
        printf("You examine the fireplace and find a hidden door!\n");
        printf("You discover a secret passage leading to...\n");
        secretRoom();
    } else {
        hallwayChoice();
    }
}

void upstairs() {
    printf("\nYou climb the creaky stairs.\n");
    printf("At the top, you see three doors.\n");
    printf("Do you want to:\n");
    printf("1. Open the first door\n");
    printf("2. Open the second door\n");
    printf("3. Open the third door\n");
    printf("Enter your choice (1-3): ");
    
    int choice;
    scanf("%d", &choice);
    
    switch (choice) {
        case 1:
            printf("You find a spooky doll that comes to life!\n");
            printf("The doll scares you and you run back downstairs!\n");
            hallwayChoice();
            break;
        case 2:
            printf("You enter a dark room and find a treasure chest!\n");
            printf("Inside is gold and a way out!\n");
            printf("You escape the haunted house! You Win!\n");
            break;
        case 3:
            printf("You see a ghost that starts chasing you!\n");
            printf("You manage to escape down the stairs!\n");
            hallwayChoice();
            break;
        default:
            printf("Invalid choice! The ghost is approaching...\n");
            upstairs();
    }
}

void secretRoom() {
    printf("\nYou enter the secret passage and find a hidden room!\n");
    printf("Inside, you see treasures and an exit door.\n");
    printf("What do you want to do?\n");
    printf("1. Take the treasure\n");
    printf("2. Leave the room\n");
    
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        printf("As you take the treasure, the room starts to shake!\n");
        printf("You barely escape as the room collapses!\n");
        printf("You made it out with treasure! You Win!\n");
    } else {
        printf("You leave the room and find a safe exit!\n");
        printf("You have escaped the haunted house! You Win!\n");
    }
}

int main() {
    srand(time(NULL));
    introduction();
    hallwayChoice();
    return 0;
}