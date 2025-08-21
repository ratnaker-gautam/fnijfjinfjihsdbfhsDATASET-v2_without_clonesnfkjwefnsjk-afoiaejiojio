//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_SIZE 1024
#define MAX_WORD_SIZE 100
#define MAX_SUMMARY_SIZE 256

// Function to count the words in a string
int word_count(const char *text) {
    int count = 0;
    char *word = strtok(text, " \n\t");
    
    while (word != NULL) {
        count++;
        word = strtok(NULL, " \n\t");
    }
    
    return count;
}

// A function to create a "summary" of the provided text 
void create_summary(const char *text, char *summary) {
    char temp[MAX_TEXT_SIZE];
    strcpy(temp, text);

    // Find number of words 
    int total_words = word_count(temp);
    
    // Just for the fun of it, let's say we can compress the text into a if-else party.
    if (total_words <= 10) {
        strcpy(summary, text);
    } else if (total_words <= 50) {
        snprintf(summary, MAX_SUMMARY_SIZE, "In a nutshell: %s", text);
    } else if (total_words <= 100) {
        snprintf(summary, MAX_SUMMARY_SIZE, "Long story short: %s", text);
    } else {
        snprintf(summary, MAX_SUMMARY_SIZE, "Too long, didn't read! Here's a summary: %.*s...", 100, text);
    }
}

// A function that pretends to be intelligent
void pretend_to_be_smart(const char *text) {
    char summary[MAX_SUMMARY_SIZE];
    
    printf("Analyzing text...\n");
    // Let's make the user think we tried really hard
    sleep(1);
    printf("Hmm, the text contains the following...\n");

    // Display word count (because numbers are cool)
    printf("Word Count: %d\n", word_count(text));
    
    // Creating the summary to impress the user
    create_summary(text, summary);
    
    // Here comes the grand reveal!
    printf("Here's the genius-level summary: \n");
    printf("%s\n", summary);
}

int main() {
    // Let’s keep things interesting!
    char text[MAX_TEXT_SIZE] = "Once upon a time in a land far, far away, there was a brave knight who was afraid of dragons. Surprisingly, he was also an amazing chef who cooked the best feasts in the kingdom. One day, he decided he could no longer avoid his fear, so he went out to confront the legendary dragon, only to find it was a friendly creature that loved playing chess and initially wanted a chef to prepare a royal banquet for its dragon friends. The knight and the dragon became the best of friends, and instead of slaying it, he invited it over for a dinner party with epic levels of garlic bread.";
    
    printf("Welcome to the Snazzy Text Summarizer 3000!\n");
    printf("=============================================\n");
    
    // Throw your text at the summarizer
    pretend_to_be_smart(text);
    
    printf("Thank you for using Snazzy Text Summarizer 3000! Remember, if you can't summarize it, just make it a series of emojis and call it a day!\n");
    
    return 0;
}