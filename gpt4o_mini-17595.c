//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCES 5
#define MAX_LENGTH 100

// Define the romantic heart structure.
typedef struct {
    char sequence[MAX_LENGTH];
    char romanticMessage[MAX_LENGTH];
} Heart;

// Function declarations.
void initializeHearts(Heart hearts[]);
void generateRandomSequence(char *sequence, int length);
void assignRomanticMessages(Heart hearts[]);
void heartToString(Heart heart);

int main() {
    Heart hearts[MAX_SEQUENCES];
    srand((unsigned int)time(NULL)); // Seed the random number generator

    // Initialize hearts with romantic DNA sequences.
    initializeHearts(hearts);
    assignRomanticMessages(hearts);
    
    printf("Welcome to the Genome Sequencing of Love!\n\n");
    
    // Display all hearts with their messages.
    for (int i = 0; i < MAX_SEQUENCES; i++) {
        printf("Heart %d:\n", i + 1);
        heartToString(hearts[i]);
        printf("\n");
    }

    return 0;
}

// Function to create random DNA sequences.
void generateRandomSequence(char *sequence, int length) {
    const char *nucleotides = "ACGT"; // The DNA bases
    for (int i = 0; i < length - 1; i++) {
        sequence[i] = nucleotides[rand() % 4];
    }
    sequence[length - 1] = '\0'; // Null terminate the string
}

// Initialize hearts with random sequences.
void initializeHearts(Heart hearts[]) {
    for (int i = 0; i < MAX_SEQUENCES; i++) {
        generateRandomSequence(hearts[i].sequence, MAX_LENGTH);
    }
}

// Function to define romantic messages associated with each heart.
void assignRomanticMessages(Heart hearts[]) {
    const char *messages[] = {
        "You make my heart race like genes in a double helix!",
        "Our love is as endless as the genetic code.",
        "With you, every mutation leads to beautiful diversity.",
        "Your love is the perfect sequence I was searching for.",
        "Together, we create the sweetest sequence of life."
    };

    for (int i = 0; i < MAX_SEQUENCES; i++) {
        strcpy(hearts[i].romanticMessage, messages[i]);
    }
}

// Function to print the heart sequence along with its romantic message.
void heartToString(Heart heart) {
    printf("DNA Sequence: %s\n", heart.sequence);
    printf("Message: %s\n", heart.romanticMessage);
}