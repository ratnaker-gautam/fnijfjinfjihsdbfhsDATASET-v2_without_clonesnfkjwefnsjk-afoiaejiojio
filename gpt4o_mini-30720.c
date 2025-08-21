//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ELEMENT_COUNT 10

typedef struct {
    char name[20];
    char symbol[3];
    int atomic_number;
    char description[100];
} Element;

void initialize_elements(Element elements[]) {
    strcpy(elements[0].name, "Hydrogen");
    strcpy(elements[0].symbol, "H");
    elements[0].atomic_number = 1;
    strcpy(elements[0].description, "Lightest and most abundant element in the universe.");
    
    strcpy(elements[1].name, "Helium");
    strcpy(elements[1].symbol, "He");
    elements[1].atomic_number = 2;
    strcpy(elements[1].description, "Second most abundant element, found in stars.");
    
    strcpy(elements[2].name, "Lithium");
    strcpy(elements[2].symbol, "Li");
    elements[2].atomic_number = 3;
    strcpy(elements[2].description, "Used in rechargeable batteries.");
    
    strcpy(elements[3].name, "Beryllium");
    strcpy(elements[3].symbol, "Be");
    elements[3].atomic_number = 4;
    strcpy(elements[3].description, "Used in aerospace components.");
    
    strcpy(elements[4].name, "Boron");
    strcpy(elements[4].symbol, "B");
    elements[4].atomic_number = 5;
    strcpy(elements[4].description, "Used in glass and ceramics.");
    
    strcpy(elements[5].name, "Carbon");
    strcpy(elements[5].symbol, "C");
    elements[5].atomic_number = 6;
    strcpy(elements[5].description, "The basis of life on Earth.");
    
    strcpy(elements[6].name, "Nitrogen");
    strcpy(elements[6].symbol, "N");
    elements[6].atomic_number = 7;
    strcpy(elements[6].description, "Makes up 78% of the Earth’s atmosphere.");
    
    strcpy(elements[7].name, "Oxygen");
    strcpy(elements[7].symbol, "O");
    elements[7].atomic_number = 8;
    strcpy(elements[7].description, "Essential for respiration in most living organisms.");
    
    strcpy(elements[8].name, "Fluorine");
    strcpy(elements[8].symbol, "F");
    elements[8].atomic_number = 9;
    strcpy(elements[8].description, "Used in toothpaste and to make Teflon.");
    
    strcpy(elements[9].name, "Neon");
    strcpy(elements[9].symbol, "Ne");
    elements[9].atomic_number = 10;
    strcpy(elements[9].description, "A noble gas that glows in neon signs.");
}

void display_elements(Element elements[]) {
    printf("%-15s %-10s %-15s %-40s\n", "Element Name", "Symbol", "Atomic Number", "Description");
    printf("-----------------------------------------------------------------------\n");
    for (int i = 0; i < ELEMENT_COUNT; i++) {
        printf("%-15s %-10s %-15d %-40s\n", elements[i].name, elements[i].symbol, elements[i].atomic_number, elements[i].description);
    }
}

void quiz(Element elements[]) {
    int score = 0;
    char answer[3];
    
    printf("Let's test your knowledge about the Periodic Table!\n");
    printf("What is the symbol for Carbon? ");
    scanf("%s", answer);
    if (strcasecmp(answer, "C") == 0) {
        printf("Correct!\n");
        score++;
    } else {
        printf("Wrong! The correct answer is C.\n");
    }

    printf("What is the atomic number of Oxygen? ");
    scanf("%s", answer);
    if (atoi(answer) == 8) {
        printf("Correct!\n");
        score++;
    } else {
        printf("Wrong! The correct answer is 8.\n");
    }

    printf("What element has the symbol 'He'? ");
    scanf("%s", answer);
    if (strcasecmp(answer, "Helium") == 0) {
        printf("Correct!\n");
        score++;
    } else {
        printf("Wrong! The correct answer is Helium.\n");
    }

    printf("Your score: %d out of 3\n", score);
}

int main() {
    Element elements[ELEMENT_COUNT];
    initialize_elements(elements);
    
    printf("Welcome to the Periodic Table Quiz!\n\n");
    
    while (1) {
        printf("1. View Periodic Table\n");
        printf("2. Take Quiz\n");
        printf("3. Exit\n");
        printf("Choose an option: ");

        int choice;
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                display_elements(elements);
                break;
            case 2:
                quiz(elements);
                break;
            case 3:
                printf("Thank you for playing! Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Try again.\n");
        }

        printf("\n");
    }

    return 0;
}