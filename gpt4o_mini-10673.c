//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TEXT_SIZE 1000
#define MAX_SUMMARY_SIZE 200

void knightly_intro() {
    printf("Greetings, noble scribe! Thou dost stand before a wondrous contraption\n");
    printf("that shall assist thee in condensing thy lofty tales into succinct\n");
    printf("summaries, worthy of being read by the courtiers of the realm.\n\n");
}

void mighty_summary(char *text, char *summary) {
    char *token;
    int word_count = 0;
    char *words[100];
    
    token = strtok(text, " ,.-!?");
    while (token != NULL && word_count < 100) {
        words[word_count++] = token;
        token = strtok(NULL, " ,.-!?");
    }
    
    // Prepare a summary of the first few words
    snprintf(summary, MAX_SUMMARY_SIZE, "In brief, %s %s.", words[0], words[1]);
    for (int i = 2; i < word_count && i < 5; i++) {
        strcat(summary, " ");
        strcat(summary, words[i]);
    }
    strcat(summary, "...");
}

void fetch_the_text(char *text) {
    printf("Pray, recite the text to be summarized, and when finished,\n");
    printf("enter 'END OF TALE'.\n");

    // Clear the buffer before input
    while (getchar() != '\n'); 
    fgets(text, MAX_TEXT_SIZE, stdin);
    text[strcspn(text, "\n")] = 0; // Remove the newline character
}

int main() {
    char noble_text[MAX_TEXT_SIZE];
    char summary[MAX_SUMMARY_SIZE];

    knightly_intro();
    
    // Fetch text
    fetch_the_text(noble_text);
    
    while (strcmp(noble_text, "END OF TALE") != 0) {
        mighty_summary(noble_text, summary);
        printf("\nLo and behold, thy summary hath been crafted:\n");
        printf("%s\n", summary);
        
        // Prompt for next text
        fetch_the_text(noble_text);
    }
    
    printf("\nThe scribe's labor hath concluded! Farewell, noble one!\n");
    
    return 0;
}