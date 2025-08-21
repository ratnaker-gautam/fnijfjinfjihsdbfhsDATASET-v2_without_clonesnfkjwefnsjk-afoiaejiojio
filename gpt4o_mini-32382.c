//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ELEMENTS 118
#define MAX_QUESTIONS 10

typedef struct {
    int atomic_number;
    char symbol[3];
    char name[30];
    char fact[100];   
} Element;

Element periodic_table[MAX_ELEMENTS] = {
    {1, "H", "Hydrogen", "Lightest and most abundant element in the universe."},
    {2, "He", "Helium", "Second lightest element, often used in balloons."},
    {3, "Li", "Lithium", "Used in rechargeable batteries."},
    {4, "Be", "Beryllium", "Used in aerospace components."},
    {5, "B", "Boron", "Used in glass and ceramics."},
    {6, "C", "Carbon", "Foundation of all life on Earth."},
    {7, "N", "Nitrogen", "Makes up 78% of the Earth's atmosphere."},
    {8, "O", "Oxygen", "Essential for respiration in many organisms."},
    {9, "F", "Fluorine", "Most reactive and electronegative element."},
    {10, "Ne", "Neon", "Used in fluorescent lights and signs."},
    // Add more elements for a complete database up to 118
    // ...
    // For this example, just a few elements are included
    {11, "Na", "Sodium", "Essential for animal life, found in salt."},
    {12, "Mg", "Magnesium", "Used in fireworks and airplane construction."},
    {13, "Al", "Aluminum", "Widely used in packaging and construction."},
    {14, "Si", "Silicon", "Key ingredient in computer chips."},
    {15, "P", "Phosphorus", "Essential for life, found in DNA."}
    // ... more elements until 118
};

void shuffle(Element elements[], int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

void quizUser() {
    printf("\nWelcome to the Periodic Table Quiz!\n");
    printf("Try to guess the name of the element based on its atomic number and symbol.\n");
    printf("You will have %d questions to answer!\n\n", MAX_QUESTIONS);

    shuffle(periodic_table, MAX_ELEMENTS);
    
    int score = 0;
    
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("Question %d: What is the name of the element with atomic number %d and symbol %s?\n",
                i + 1, periodic_table[i].atomic_number, periodic_table[i].symbol);
        
        char answer[30];
        printf("Your answer: ");
        scanf("%s", answer);

        // Compare user's answer with the correct answer
        if (strcasecmp(answer, periodic_table[i].name) == 0) {
            printf("Correct! 🎉\n");
            printf("Fun Fact: %s\n\n", periodic_table[i].fact);
            score++;
        } else {
            printf("Incorrect! 😢 The correct answer is %s.\n", periodic_table[i].name);
            printf("Fun Fact: %s\n\n", periodic_table[i].fact);
        }
    }

    printf("Quiz finished! Your score is %d out of %d.\n", score, MAX_QUESTIONS);
    printf("Thank you for playing! Keep exploring the wonders of Chemistry! 🌟\n");
}

int main() {
    quizUser();
    return 0;
}