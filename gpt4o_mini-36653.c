//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: funny
#include <stdio.h> // This library helps us to print, because without printing, where's the fun?
#include <stdlib.h> // For those fancy memory allocations and other magical things
#include <string.h> // Our string ninja! Helps in handling text with flair

#define MAX_WORDS 1000 // Maximum number of words we are ready to count, like a bouncer at a trendy bar
#define MAX_WORD_LENGTH 100 // The longest word we can deal with, longer than your longest sneeze

// Function to check if a character is a word-breaker.
// Because sometimes, punctuation tries to ruin a good time!
int is_word_breaker(char c) {
    return (c == ' ' || c == '\n' || c == '\t' || c == ',' || c == '.' || c == '!' || c == '?' || c == ';');
}

// Function to count words in a given text
int count_words(FILE *file) {
    char word[MAX_WORD_LENGTH]; // Placeholder for words we are about to encounter
    int word_count = 0; // The elusive final number we seek, like a treasure at an end of a riddle
    char ch;

    while ((ch = fgetc(file)) != EOF) { // Keep fetching characters until we reach the end of the file
        if (is_word_breaker(ch)) { // If we hit a word-breaker
            if (strlen(word) > 0) { // If our current word has any length to it, let's count it!
                word_count++;
                memset(word, 0, sizeof(word)); // Reset the word for our next adventure
            }
        } else {
            strncat(word, &ch, 1); // Add the character to our current word, one char at a time, like building a sandwich!
        }
    }

    // If there's a word still hanging at the end, count it too! 
    if (strlen(word) > 0) {
        word_count++;
    }

    return word_count; // Return the glorious total number of words counted
}

int main(int argc, char *argv[]) {
    if (argc < 2) { // If you didn’t send a file name, you're in for a treat—-just kidding, that's a big no-no!
        printf("Oops! You forgot the file. Please provide the file name as an argument. (Like a good buddy!)\n");
        return 1; // Gotta keep it classy and return an error code
    }

    FILE *file = fopen(argv[1], "r"); // Open the file so we can closely examine its delightful wordy contents

    if (file == NULL) { // If we can't seem to open it, let's pretend it was 'too cool for school'
        printf("Yikes! I couldn't open the file '%s'. You sure it's there? Try again, buddy!\n", argv[1]);
        return 1; // Leaving our fancy party in disgrace!
    }

    int total_words = count_words(file); // Time to dive into the wild world of counting

    fclose(file); // Remember to close the door behind you—let’s be polite, folks!

    printf("Hooray! 🎉 We counted a total of %d fantastic words in the file '%s'.\n", total_words, argv[1]);
    return 0; // Success! Like cooking a fancy meal without burning the kitchen down!
}