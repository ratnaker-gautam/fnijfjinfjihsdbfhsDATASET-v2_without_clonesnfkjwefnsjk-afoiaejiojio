//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOVERS 5
#define NAME_LENGTH 50

// Struct to hold the details of each lover.
typedef struct {
    char name[NAME_LENGTH];
    char family[NAME_LENGTH];
    int fate; // 1 for love, 0 for tragic end
} Lover;

// Function to create a new lover
Lover createLover(char* name, char* family, int fate) {
    Lover newLover;
    strncpy(newLover.name, name, NAME_LENGTH);
    strncpy(newLover.family, family, NAME_LENGTH);
    newLover.fate = fate;
    return newLover;
}

// Function to print the details of each lover
void printLovers(Lover lovers[], int count) {
    printf("\nThe Tale of the Star-Crossed Lovers:\n");
    printf("---------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Family: %s, Fate: %s\n", 
            lovers[i].name, 
            lovers[i].family, 
            lovers[i].fate ? "Love Prevails" : "A Tragic End");
    }
    printf("---------------------------------------\n");
}

// Function to visualize the love story
void visualizeLoveStory(Lover lovers[], int count) {
    printf("\nVisualizing the Forbidden Love:\n");
    printf("=================================\n");
    
    for (int i = 0; i < count; i++) {
        printf("%s from the House of %s ", lovers[i].name, lovers[i].family);
        if (lovers[i].fate) {
            printf("is united in love!\n");
        } else {
            printf("is doomed to a tragic fate!\n");
        }
    }
    
    printf("=================================\n");
}

// Main function
int main() {
    printf("Welcome to the Enchanted World of Verona!\n");

    // Array of lovers
    Lover lovers[MAX_LOVERS];
    int count = 0;

    // Creating lovers
    lovers[count++] = createLover("Romeo", "Montague", 0);  // Tragic fate
    lovers[count++] = createLover("Juliet", "Capulet", 0);  // Tragic fate
    lovers[count++] = createLover("Benvolio", "Montague", 1); // Love prevails
    lovers[count++] = createLover("Mercutio", "Montague", 0); // Tragic fate
    lovers[count++] = createLover("Tybalt", "Capulet", 0);      // Tragic fate

    // Print details of lovers
    printLovers(lovers, count);

    // Visualize the love story
    visualizeLoveStory(lovers, count);

    printf("Alas, the tragedy of love in Verona unfolds...\n");
    return 0;
}