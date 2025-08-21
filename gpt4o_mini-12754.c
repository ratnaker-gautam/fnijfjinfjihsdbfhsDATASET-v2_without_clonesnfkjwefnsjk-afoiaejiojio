//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

// Function to perform a linear search through a character array
int linearSearch(char* arr, char target) {
    for (int i = 0; i < strlen(arr); i++) {
        if (arr[i] == target) {
            return i; // Return index of the found target
        }
    }
    return -1; // Return -1 if target is not found
}

// Logger function to imitate Watson's narration
void logEntry(char* entry) {
    printf("[Watson's Notes]: %s\n", entry);
}

// Character array representing clues left at a crime scene
void fetchClues(char* clues) {
    logEntry("Investigating the scene for clues...");
    strcpy(clues, "aBcDeFgHiJkLmNoPqRsTuVwXyZ");
    logEntry("Clues properly assembled from the scene.");
}

// Function to identify and divulge the result of the search
void unveilResults(int result, char target) {
    if (result != -1) {
        printf("[Sherlock Holmes]: Ah, Watson! The letter '%c' was found at index: %d.\n", target, result);
    } else {
        printf("[Sherlock Holmes]: Alas! The letter '%c' eludes us in this mystery.\n", target);
    }
}

// Main investigation function
int main() {
    char clues[50]; // To store clues from the crime scene
    char target = 'H'; // The target we are searching for
    int position; // To hold the position of our search

    logEntry("The game is afoot! We must uncover the identity of the target.");
    fetchClues(clues);

    logEntry("Proceeding with the search...");
    position = linearSearch(clues, target);
    unveilResults(position, target);

    // Let's search for another letter, shall we?
    target = 'Z';
    logEntry("Let us test our luck with another letter...");
    position = linearSearch(clues, target);
    unveilResults(position, target);
    
    // Let's also analyze the end of the clues for completeness
    target = 'a';
    logEntry("Searching for the lowercase letter 'a'...");
    position = linearSearch(clues, target);
    unveilResults(position, target);

    logEntry("Investigation complete. We shall uncover more mysteries another day.");
    return 0;
}