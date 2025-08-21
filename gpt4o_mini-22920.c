//GPT-4o-mini DATASET v1.0 Category: Genome Sequencing Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SEQUENCES 100
#define SEQUENCE_LENGTH 50

// Function prototypes
void generateRandomDNA(char *sequence, int length);
void displaySequeces(char sequences[MAX_SEQUENCES][SEQUENCE_LENGTH], int count);
int searchSequence(char sequences[MAX_SEQUENCES][SEQUENCE_LENGTH], int count, const char *query);

int main() {
    char sequences[MAX_SEQUENCES][SEQUENCE_LENGTH];
    int totalSequences = 0;
    char choice;
    char query[SEQUENCE_LENGTH];

    srand(time(NULL)); // Seed for random number generation.

    while (1) {
        printf("Welcome to the Genome Sequencing Simulator!\n");
        printf("Please choose an option:\n");
        printf("1. Generate a new random DNA sequence\n");
        printf("2. Display all generated DNA sequences\n");
        printf("3. Search for a specific sequence\n");
        printf("4. Exit the program\n");
        printf("Your choice: ");
        
        choice = getchar();
        getchar(); // To consume newline character after input.

        switch (choice) {
            case '1':
                if (totalSequences < MAX_SEQUENCES) {
                    generateRandomDNA(sequences[totalSequences], SEQUENCE_LENGTH - 1);
                    sequences[totalSequences][SEQUENCE_LENGTH - 1] = '\0'; // Null-terminate the string.
                    printf("Generated Sequence %d: %s\n\n", totalSequences + 1, sequences[totalSequences]);
                    totalSequences++;
                } else {
                    printf("Maximum number of sequences generated. Please delete some to add new ones.\n\n");
                }
                break;
            case '2':
                displaySequeces(sequences, totalSequences);
                break;
            case '3':
                printf("Enter the sequence to search: ");
                fgets(query, SEQUENCE_LENGTH, stdin);
                query[strcspn(query, "\n")] = 0; // Remove the newline character.
                int foundIndex = searchSequence(sequences, totalSequences, query);
                if (foundIndex != -1) {
                    printf("Sequence found at index %d: %s\n\n", foundIndex, sequences[foundIndex]);
                } else {
                    printf("Sequence not found.\n\n");
                }
                break;
            case '4':
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n\n");
        }
    }

    return 0;
}

// Function to generate a random DNA sequence.
void generateRandomDNA(char *sequence, int length) {
    const char nucleotides[] = "ACGT"; // The four bases of DNA
    for (int i = 0; i < length; i++) {
        sequence[i] = nucleotides[rand() % 4]; // Randomly select a nucleotide.
    }
}

// Function to display all generated sequences.
void displaySequeces(char sequences[MAX_SEQUENCES][SEQUENCE_LENGTH], int count) {
    if (count == 0) {
        printf("No sequences generated yet.\n\n");
        return;
    }
    printf("Displaying all %d generated sequences:\n", count);
    for (int i = 0; i < count; i++) {
        printf("Sequence %d: %s\n", i + 1, sequences[i]);
    }
    printf("\n");
}

// Function to search for a specific sequence in the list.
int searchSequence(char sequences[MAX_SEQUENCES][SEQUENCE_LENGTH], int count, const char *query) {
    for (int i = 0; i < count; i++) {
        if (strcmp(sequences[i], query) == 0) {
            return i; // Found the sequence, return its index.
        }
    }
    return -1; // Sequence not found.
}