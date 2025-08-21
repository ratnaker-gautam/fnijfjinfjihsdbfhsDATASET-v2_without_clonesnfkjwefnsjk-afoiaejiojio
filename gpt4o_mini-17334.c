//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 50
#define MAX_WORDS 100

// Function declarations
void print_welcome_message();
void read_lines(char lines[][MAX_LINE_LENGTH], int *line_count);
void process_lines(char lines[][MAX_LINE_LENGTH], int line_count);
void count_words_in_line(char *line, int *word_count, char words[][MAX_WORD_LENGTH]);
void display_word_count(int word_count, char words[][MAX_WORD_LENGTH]);

int main() {
    char lines[100][MAX_LINE_LENGTH];
    int line_count = 0;

    print_welcome_message();
    read_lines(lines, &line_count);
    process_lines(lines, line_count);
    
    printf("Thank you for using the cheerful text processor! Have a fantastic day!\n");
    return 0;
}

void print_welcome_message() {
    printf("🌟 Welcome to the Cheerful Text Processor! 🌟\n");
    printf("Let's have some fun analyzing your text!\n");
    printf("Please enter your text (type 'END' on a new line to finish):\n");
}

void read_lines(char lines[][MAX_LINE_LENGTH], int *line_count) {
    char buffer[MAX_LINE_LENGTH];

    while (1) {
        fgets(buffer, MAX_LINE_LENGTH, stdin);
        // Remove newline character from entry
        buffer[strcspn(buffer, "\n")] = 0;

        if (strcmp(buffer, "END") == 0) {
            break;
        }
        
        // Save line to lines array
        strcpy(lines[*line_count], buffer);
        (*line_count)++;
    }
}

void process_lines(char lines[][MAX_LINE_LENGTH], int line_count) {
    printf("\n🎉 Let's see how many words we've got! 🎉\n");

    for (int i = 0; i < line_count; i++) {
        int word_count = 0;
        char words[MAX_WORDS][MAX_WORD_LENGTH];

        count_words_in_line(lines[i], &word_count, words);
        printf("Line %d has %d words: \n", (i + 1), word_count);
        display_word_count(word_count, words);
    }
}

void count_words_in_line(char *line, int *word_count, char words[][MAX_WORD_LENGTH]) {
    char *token = strtok(line, " ");
    
    while (token != NULL) {
        strcpy(words[*word_count], token);
        (*word_count)++;
        token = strtok(NULL, " ");
    }
}

void display_word_count(int word_count, char words[][MAX_WORD_LENGTH]) {
    for (int i = 0; i < word_count; i++) {
        printf(" - %s\n", words[i]);
    }
}