//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100

void display_intro() {
    printf("Welcome to the Scientific Exploration Adventure!\n");
    printf("In this game, you will navigate through different environments and make decisions.\n");
    printf("Choose wisely, as each choice may lead to discovery or danger!\n\n");
}

void explore_lab() {
    printf("You find yourself in a high-tech laboratory filled with equipment and experiments.\n");
    printf("Choices:\n");
    printf("1. Inspect the microscope.\n");
    printf("2. Analyze the chemical specimen.\n");
    printf("3. Leave the lab and head to the library.\n");
}

void explore_library() {
    printf("The library is full of ancient tomes and modern research papers.\n");
    printf("Choices:\n");
    printf("1. Read a tome on quantum physics.\n");
    printf("2. Research alien biology in a digital database.\n");
    printf("3. Leave the library and return to the lab.\n");
}

void inspect_microscope() {
    printf("You peered into the microscope and discovered a new microorganism!\n");
    printf("You gain 10 points of scientific knowledge!\n\n");
}

void analyze_chemical() {
    printf("Upon analyzing the chemical, you accidentally create a small explosion!\n");
    printf("You lose 5 points of health!\n\n");
}

void read_tome() {
    printf("The tome reveals secrets of the universe, granting you 15 points of wisdom!\n\n");
}

void research_biology() {
    printf("You find a blueprint of an alien life form, earning you 20 points of discovery!\n\n");
}

int main() {
    int choice;
    char input[MAX_INPUT];

    display_intro();

    while (1) {
        printf("You are in a (1) Laboratory or (2) Library. Choose your location (1/2): ");
        fgets(input, MAX_INPUT, stdin);
        choice = atoi(input);

        if (choice == 1) {
            explore_lab();
            printf("Enter your choice: ");
            fgets(input, MAX_INPUT, stdin);
            choice = atoi(input);
            if (choice == 1) {
                inspect_microscope();
            } else if (choice == 2) {
                analyze_chemical();
            } else if (choice == 3) {
                continue;
            } else {
                printf("Invalid choice. Try again.\n\n");
            }
        } else if (choice == 2) {
            explore_library();
            printf("Enter your choice: ");
            fgets(input, MAX_INPUT, stdin);
            choice = atoi(input);
            if (choice == 1) {
                read_tome();
            } else if (choice == 2) {
                research_biology();
            } else if (choice == 3) {
                continue;
            } else {
                printf("Invalid choice. Try again.\n\n");
            }
        } else {
            printf("Invalid location. Please enter 1 for Laboratory or 2 for Library.\n\n");
        }

        printf("Do you want to continue exploring? (yes/no): ");
        fgets(input, MAX_INPUT, stdin);
        if (strncmp(input, "no", 2) == 0) {
            printf("Thank you for playing! Your adventure ends here.\n");
            break;
        }
    }
    return 0;
}