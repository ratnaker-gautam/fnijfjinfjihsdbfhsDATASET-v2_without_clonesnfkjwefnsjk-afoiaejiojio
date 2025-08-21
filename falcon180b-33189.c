//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the maximum number of patterns
#define MAX_PATTERNS 1000

// Define the maximum length of a pattern
#define MAX_LENGTH 1000

// Define the maximum number of characters in a pattern
#define MAX_CHARS 1000

// Define the number of patterns to generate
#define NUM_PATTERNS 10

// Define the number of characters in the character set
#define NUM_CHARS 26

// Define the character set
char charset[] = "abcdefghijklmnopqrstuvwxyz";

// Define the patterns
char patterns[MAX_PATTERNS][MAX_LENGTH];

// Define the lengths of the patterns
int lengths[MAX_PATTERNS];

// Function to generate a random string
void generate_string(char* str, int length) {
    // Initialize the string with random characters
    for (int i = 0; i < length; i++) {
        str[i] = charset[rand() % NUM_CHARS];
    }
}

// Function to generate a random pattern
void generate_pattern(int index) {
    // Generate a random length for the pattern
    lengths[index] = rand() % MAX_LENGTH + 1;
    
    // Generate the pattern
    generate_string(patterns[index], lengths[index]);
}

// Function to print a pattern
void print_pattern(int index) {
    printf("%s\n", patterns[index]);
}

// Function to print all patterns
void print_all_patterns() {
    for (int i = 0; i < NUM_PATTERNS; i++) {
        print_pattern(i);
    }
}

// Function to save patterns to a file
void save_patterns_to_file() {
    FILE* file = fopen("patterns.txt", "w");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }
    
    for (int i = 0; i < NUM_PATTERNS; i++) {
        fprintf(file, "%s\n", patterns[i]);
    }
    
    fclose(file);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Generate the patterns
    for (int i = 0; i < NUM_PATTERNS; i++) {
        generate_pattern(i);
    }
    
    // Print the patterns
    printf("Patterns:\n");
    print_all_patterns();
    
    // Save the patterns to a file
    printf("Saving patterns to file...\n");
    save_patterns_to_file();
    
    return 0;
}