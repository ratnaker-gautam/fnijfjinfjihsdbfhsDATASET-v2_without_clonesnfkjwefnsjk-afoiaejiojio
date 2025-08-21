//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THEORIES 10
#define MAX_LENGTH 140

// Conspiracy theory structures
typedef struct {
    char theory[MAX_LENGTH];
    int probability;
} theory_t;

// Function to generate random numbers between min and max
int rand_range(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Function to generate conspiracy theories
void generate_theories(theory_t theories[]) {
    int i;

    // Set initial theories
    strcpy(theories[0].theory, "The moon landing was faked.");
    theories[0].probability = 30;

    strcpy(theories[1].theory, "The Illuminati controls the world.");
    theories[1].probability = 50;

    strcpy(theories[2].theory, "Lizards rule the Earth.");
    theories[2].probability = 20;

    strcpy(theories[3].theory, "The US government is hiding extraterrestrial life.");
    theories[3].probability = 40;

    strcpy(theories[4].theory, "Flat Earth Theory is true.");
    theories[4].probability = 10;

    strcpy(theories[5].theory, "The Holocaust never happened.");
    theories[5].probability = 5;

    strcpy(theories[6].theory, "The 9/11 attacks were an inside job.");
    theories[6].probability = 60;

    strcpy(theories[7].theory, "The MK-Ultra project mind control experiments are real.");
    theories[7].probability = 35;

    strcpy(theories[8].theory, "The Freemasons control the world's finances.");
    theories[8].probability = 25;

    strcpy(theories[9].theory, "The New World Order is planning to enslave humanity.");
    theories[9].probability = 70;

    // Shuffle theories using Fisher-Yates algorithm
    for (i = NUM_THEORIES - 1; i > 0; i--) {
        int j = rand_range(0, i);
        theory_t temp = theories[i];
        theories[i] = theories[j];
        theories[j] = temp;
    }
}

// Function to print a conspiracy theory with its probability
void print_theory(theory_t theory) {
    int probability = theory.probability;
    char theory_str[MAX_LENGTH];

    strcpy(theory_str, theory.theory);

    printf("Theory: %s\n", theory_str);
    printf("Probability: %d%%\n\n", probability);
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Allocate memory for conspiracy theories
    theory_t theories[NUM_THEORIES];

    // Generate conspiracy theories
    generate_theories(theories);

    // Print a random conspiracy theory
    print_theory(theories[0]);

    return 0;
}