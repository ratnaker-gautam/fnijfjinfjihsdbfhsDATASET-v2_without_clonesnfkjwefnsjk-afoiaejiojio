//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void introduction() {
    printf("Welcome to the Mystical Forest!\n");
    printf("You are an explorer seeking the lost treasure of the ancient Elves.\n");
    printf("Your choices will dictate your fate!\n");
}

void forest_entry() {
    int choice;
    printf("\nYou enter the forest filled with towering trees and eerie sounds.\n");
    printf("You can:\n");
    printf("1. Walk deeper into the forest.\n");
    printf("2. Climb a tree to get a better view.\n");
    printf("3. Set up camp and rest for a while.\n");
    printf("Enter your choice (1-3): ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            deeper_forest();
            break;
        case 2:
            climb_tree();
            break;
        case 3:
            camp();
            break;
        default:
            printf("Invalid choice! Please choose again.\n");
            forest_entry();
            break;
    }
}

void deeper_forest() {
    int choice;
    printf("\nYou venture deeper into the forest and discover a sparkling river.\n");
    printf("You can:\n");
    printf("1. Follow the river upstream.\n");
    printf("2. Sit by the river and rest.\n");
    printf("3. Search the river for any treasures.\n");
    printf("Enter your choice (1-3): ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            follow_river();
            break;
        case 2:
            rest_by_river();
            break;
        case 3:
            search_river();
            break;
        default:
            printf("Invalid choice! Please choose again.\n");
            deeper_forest();
            break;
    }
}

void climb_tree() {
    printf("\nYou climb the tree and see a vast expanse of the forest.\n");
    printf("From your vantage point, you spot something shiny in the distance.\n");
    printf("You decide to:\n");
    printf("1. Climb down and investigate the shiny object.\n");
    printf("2. Stay up in the tree and observe your surroundings.\n");
    printf("Enter your choice (1-2): ");
    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            investigate_shiny_object();
            break;
        case 2:
            stay_and_observe();
            break;
        default:
            printf("Invalid choice! Please choose again.\n");
            climb_tree();
            break;
    }
}

void camp() {
    printf("\nYou set up camp and rest for a while.\n");
    printf("After some time, you hear noises around your campsite.\n");
    printf("You can:\n");
    printf("1. Investigate the noises.\n");
    printf("2. Ignore the noises and continue resting.\n");
    printf("3. Pack up and leave the campsite.\n");
    printf("Enter your choice (1-3): ");
    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            investigate_noises();
            break;
        case 2:
            continue_resting();
            break;
        case 3:
            leave_campsite();
            break;
        default:
            printf("Invalid choice! Please choose again.\n");
            camp();
            break;
    }
}

// Additional functions that simulate outcomes and different paths in the game
void follow_river() {
    printf("\nYou follow the river upstream and find a hidden waterfall.\n");
    printf("At the base of the waterfall lies the treasure of the Elves!\n");
    printf("Congratulations! You have found the lost treasure!\n");
}

void rest_by_river() {
    printf("\nWhile resting by the river, you hear a soft melody.\n");
    printf("Suddenly, a fairy appears and grants you a wish!\n");
    printf("What will you wish for?\n");
    printf("1. More treasures.\n");
    printf("2. Safe passage out of the forest.\n");
    printf("Enter your choice (1-2): ");
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1)
        printf("You have received more treasures!\n");
    else
        printf("You have achieved safe passage out of the forest!\n");

    printf("Game Over.\n");
}

void search_river() {
    printf("\nYou search the river and find a glowing fish.\n");
    printf("The fish grants you a single wish.\n");
    printf("What will you wish for?\n");
    printf("1. Unlimited riches.\n");
    printf("2. Wisdom.\n");
    printf("Enter your choice (1-2): ");
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1)
        printf("You are now the richest explorer in history!\n");
    else
        printf("You have gained wisdom that will guide you for life!\n");
    
    printf("Game Over.\n");
}

void investigate_shiny_object() {
    printf("\nAs you approach the shiny object, you find an ancient amulet.\n");
    printf("The amulet grants you magical powers!\n");
    printf("Game Over.\n");
}

void stay_and_observe() {
    printf("\nYou stay in the tree too long and fall asleep.\n");
    printf("When you wake up, it is dark, and you are lost!\n");
    printf("Game Over.\n");
}

void investigate_noises() {
    printf("\nYou investigate the noises and find a group of friendly forest creatures.\n");
    printf("They share their food and offer you a companion for the journey!\n");
    printf("Game Over.\n");
}

void continue_resting() {
    printf("\nIgnoring the noises, you drift into a deep sleep.\n");
    printf("But alas, you're robbed by mischievous raccoons!\n");
    printf("Game Over.\n");
}

void leave_campsite() {
    printf("\nYou quickly pack up and leave the campsite.\n");
    printf("However, you get lost in the woods and never find your way out.\n");
    printf("Game Over.\n");
}

int main() {
    introduction();
    forest_entry();
    return 0;
}