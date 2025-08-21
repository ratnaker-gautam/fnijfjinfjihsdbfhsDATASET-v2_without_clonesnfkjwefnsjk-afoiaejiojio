//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_LENGTH 1024

// The noble scribe shall count the words in the given scroll
int count_words(const char* parchment) {
    int in_word = 0;
    int word_count = 0;
    
    while (*parchment) {
        // If we encounter a white space, and we were in a word, we increment the count
        if (*parchment == ' ' || *parchment == '\n' || *parchment == '\t') {
            if (in_word) {
                in_word = 0; // End of a word
                word_count++;
            }
        } else { 
            in_word = 1; // We are inside a word
        }
        parchment++;
    }
    
    // Account for the last word if parchment does not end with a space
    if (in_word) {
        word_count++;
    }
    
    return word_count;
}

// The royal function to read the scroll and count the words
void read_scroll_and_count_words() {
    FILE *scroll;
    char parchment[MAX_LENGTH];
    
    // Ye declare the parchment from which we read the words
    printf("Hark! Please enter the name of the scroll file: ");
    char filename[100];
    scanf("%99s", filename);
    
    scroll = fopen(filename, "r");
    if (!scroll) {
        printf("Alas, the scroll could not be found! Please ensure the correct name.\n");
        return;
    }
    
    int total_words = 0;
    while (fgets(parchment, MAX_LENGTH, scroll)) {
        total_words += count_words(parchment);
    }
    
    fclose(scroll);
    printf("Verily, the scroll contains %d words! May thy quest be fruitful!\n", total_words);
}

// The main event - where the scribe executes the word count task
int main() {
    printf("Welcome, noble user of the Word Count Tool!\n");
    printf("This tool shall assist thee in counting the words within thy scrolls.\n\n");
    
    read_scroll_and_count_words();
    
    printf("Farewell, and may the winds of fortune guide your writings!\n");
    
    return 0;
}