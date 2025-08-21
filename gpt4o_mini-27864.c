//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1024
#define TRUE 1
#define FALSE 0

// Function declaration
void clear_buffer();
int count_words(const char *text);
void surprise_message();

int main() {
    char text[MAX_SIZE];
    
    surprise_message();
    
    printf("Surprise! I'm going to count the words in your text!\n");
    printf("Please enter your text (end with a line containing only '.' to finish):\n");

    // Read input until user enters just '.'
    while (TRUE) {
        fgets(text, MAX_SIZE, stdin);
        if (strcmp(text, ".\n") == 0) {
            break;
        }
        
        // Count words in the input and display the number
        int word_count = count_words(text);
        printf("Wow, you told me %d words!\n", word_count);
    }
    
    printf("Thanks for sharing your words! Session ended.\n");
    return 0;
}

// Function to count the words in a given text 
int count_words(const char *text) {
    int in_word = FALSE;
    int word_count = 0;
    
    // Iterate through each character in the text
    for (int i = 0; i < strlen(text); i++) {
        // If character is a letter or digit, we are in a word
        if (isalnum(text[i])) {
            if (!in_word) {
                in_word = TRUE; // We found a new word!
                word_count++;
            }
        } else {
            in_word = FALSE; // Not in a word anymore
        }
    }
    return word_count;
}

// Function to display a surprise message at the start
void surprise_message() {
    printf("🎉🎉 Surprise! 🎉🎉\n");
    printf("Get ready to know how many words you're about to share!\n");
    printf("_____________________________ \n");
    printf("Let's start counting...\n");
    printf("_____________________________ \n");
}

// Clear the stdin buffer (not used in this example, but handy)
void clear_buffer() {
    while (getchar() != '\n'); // Discard characters until newline
}