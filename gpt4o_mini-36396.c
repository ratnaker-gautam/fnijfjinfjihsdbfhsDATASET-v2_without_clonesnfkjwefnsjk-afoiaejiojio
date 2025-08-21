//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 256
#define SUMMARY_LIMIT 5

// Structure to hold the text lines
typedef struct {
    char lines[MAX_LINES][MAX_LENGTH];
    int count;
} Text;

// Function to read text from user
void read_text(Text *text) {
    printf("Oh, dear heart, pour your words into my embrace.\n");
    printf("Enter text line by line (type 'END' to finish):\n");
    
    text->count = 0;
    while (text->count < MAX_LINES) {
        char buffer[MAX_LENGTH];
        fgets(buffer, MAX_LENGTH, stdin);
        // Remove newline character
        buffer[strcspn(buffer, "\n")] = 0;
        
        if (strcmp(buffer, "END") == 0) {
            break;
        }
        
        strcpy(text->lines[text->count++], buffer);
    }
}

// Function to summarize the text
void summarize_text(Text *text) {
    printf("\nIn the silence of the stars, here lies your beautiful summary:\n");
    
    for (int i = 0; i < text->count && i < SUMMARY_LIMIT; i++) {
        // You may imagine each line as a romantic whisper being shared
        printf("%d. %s\n", i + 1, text->lines[i]);
    }
    
    if (text->count > SUMMARY_LIMIT) {
        printf("And so, my love, we delight in the essence of your thoughts, limited yet profound,\n");
    } else {
        printf("Each line a treasure, singing the melody of your essence.\n");
    }
}

int main() {
    Text myText;
    
    read_text(&myText);
    summarize_text(&myText);
    
    printf("\nOh, how beautiful it is to weave our words together, tender as the evening breeze.\n");
    
    return 0;
}