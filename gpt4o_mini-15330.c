//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

void introduction() {
    printf("Welcome to the Sherlock Holmes Text-Based Adventure!\n");
    printf("You are Sherlock Holmes, the world's greatest detective.\n");
    printf("A new case has emerged, and it requires your keen intellect!\n");
    printf("-------------------------------------------------------------\n\n");
}

void choice1() {
    printf("You receive a letter from Scotland Yard regarding a murder case.\n");
    printf("What would you like to do?\n");
    printf("1. Go to the crime scene.\n");
    printf("2. Visit Dr. Watson first.\n");
    
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        printf("You arrive at the crime scene where the victim, Mr. Smith, has been found dead.\n");
        choice2();
    } else if (choice == 2) {
        printf("You visit Dr. Watson who shares information about the victim's background.\n");
        choice3();
    } else {
        printf("Invalid choice, please choose 1 or 2.\n");
        choice1();
    }
}

void choice2() {
    printf("At the crime scene, you see a shattered vase and a bloody handkerchief.\n");
    printf("What will you investigate?\n");
    printf("1. Examine the vase.\n");
    printf("2. Examine the handkerchief.\n");
    
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        printf("You find a hidden note inside the vase!\n");
        printf("It indicates Mr. Smith was in possession of a fraudulent painting.\n");
        printf("Perhaps the murderer was after it?\n");
        conclusion();
    } else if (choice == 2) {
        printf("You find a monogram on the handkerchief that leads you to Lady Margaret.\n");
        choice4();
    } else {
        printf("Invalid choice, please choose 1 or 2.\n");
        choice2();
    }
}

void choice3() {
    printf("Dr. Watson suggests you may want to meet the victim's business partner.\n");
    printf("What will you do?\n");
    printf("1. Go to the partner's office.\n");
    printf("2. Stay with Watson and discuss the case.\n");
    
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        printf("You arrive at the office, where the partner seems nervous.\n");
        choice4();
    } else if (choice == 2) {
        printf("You and Watson discuss various suspects and alibis.\n");
        choice2();
    } else {
        printf("Invalid choice, please choose 1 or 2.\n");
        choice3();
    }
}

void choice4() {
    printf("After gathering evidence, you confront both the partner and Lady Margaret.\n");
    printf("Who will you accuse?\n");
    printf("1. Accuse the business partner.\n");
    printf("2. Accuse Lady Margaret.\n");

    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        printf("You accuse the partner, revealing that he forged paintings to cover his losses in the market!\n");
        conclusion();
    } else if (choice == 2) {
        printf("You accuse Lady Margaret, but she has an ironclad alibi.\n");
        printf("It appears you have made a mistake.\n");
        printf("Game Over.\n");
    } else {
        printf("Invalid choice, please choose 1 or 2.\n");
        choice4();
    }
}

void conclusion() {
    printf("Congratulations, you have solved the case!\n");
    printf("With your deduction skills, Scotland Yard can arrest the murderer!\n");
    printf("Thank you for playing!\n");
}

int main() {
    introduction();
    choice1();
    return 0;
}