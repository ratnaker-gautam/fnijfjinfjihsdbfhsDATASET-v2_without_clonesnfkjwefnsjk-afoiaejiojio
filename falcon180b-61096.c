//Falcon-180B DATASET v1.0 Category: Genome Sequencing Simulator ; Style: Alan Turing
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

#define MAX_SEQUENCE_LENGTH 1000000 // Maximum length of sequence to be generated
#define MAX_BASES 4 // Maximum number of bases (A,C,G,T)
#define MAX_MUTATIONS 50 // Maximum number of mutations to be introduced
#define MUTATION_RATE 0.001 // Probability of mutation occurring
#define MIN_SEQUENCE_LENGTH 100 // Minimum length of sequence to be generated
#define MAX_NUM_SEQUENCES 1000 // Maximum number of sequences to be generated

// Function to generate a random DNA sequence of specified length
char* generateSequence(int length) {
    char* sequence = (char*)malloc(length + 1); // Allocate memory for sequence and null terminator
    for(int i = 0; i < length; i++) {
        sequence[i] = 'A' + rand() % MAX_BASES; // Generate random base and add to sequence
    }
    sequence[length] = '\0'; // Add null terminator to end of sequence
    return sequence;
}

// Function to introduce mutations into a DNA sequence
void introduceMutations(char* sequence, int numMutations) {
    for(int i = 0; i < numMutations; i++) {
        int position = rand() % strlen(sequence); // Choose random position in sequence
        char base = 'A' + rand() % MAX_BASES; // Choose random base
        sequence[position] = base; // Replace original base with new base
    }
}

// Function to print a DNA sequence
void printSequence(char* sequence) {
    printf("%s\n", sequence);
}

// Function to free memory allocated for a DNA sequence
void freeSequence(char* sequence) {
    free(sequence);
}

// Function to generate multiple DNA sequences
void generateSequences(int numSequences, int minLength, int maxLength) {
    srand(time(NULL)); // Seed random number generator with current time
    for(int i = 0; i < numSequences; i++) {
        int length = rand() % (maxLength - minLength + 1) + minLength; // Choose random length between minLength and maxLength
        char* sequence = generateSequence(length); // Generate random DNA sequence of specified length
        introduceMutations(sequence, rand() % MAX_MUTATIONS + 1); // Introduce random number of mutations
        printSequence(sequence); // Print sequence to console
        freeSequence(sequence); // Free memory allocated for sequence
    }
}

int main() {
    int numSequences, minLength, maxLength;
    printf("Enter number of sequences to be generated: ");
    scanf("%d", &numSequences);
    printf("Enter minimum length of sequence: ");
    scanf("%d", &minLength);
    printf("Enter maximum length of sequence: ");
    scanf("%d", &maxLength);
    if(numSequences <= 0 || minLength <= 0 || maxLength <= 0 || maxLength < minLength) {
        printf("Invalid input. Exiting program.\n");
        return 1;
    }
    generateSequences(numSequences, minLength, maxLength);
    return 0;
}