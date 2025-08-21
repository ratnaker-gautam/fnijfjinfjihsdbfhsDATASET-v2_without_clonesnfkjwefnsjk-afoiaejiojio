//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100

void display_intro() {
    printf("=============================================\n");
    printf("           Retro C Word Count Tool         \n");
    printf("=============================================\n");
    printf("This tool will count the number of words,\n");
    printf("lines, and characters in the provided text.\n");
    printf("Simply type your text followed by EOF (CTRL+D)\n");
    printf("when you are ready to get the counts!\n");
    printf("=============================================\n");
}

void count_words_lines_characters(FILE *input_file) {
    char line[MAX_LINE_LENGTH];
    int line_count = 0;
    int word_count = 0;
    int char_count = 0;
    int in_word = 0;

    while (fgets(line, sizeof(line), input_file)) {
        line_count++;
        char_count += strlen(line);

        for (int i = 0; line[i] != '\0'; i++) {
            // Check for a word
            if ((line[i] == ' ' || line[i] == '\n' || line[i] == '\t')) {
                if (in_word) {
                    in_word = 0;
                }
            } else {
                if (!in_word) {
                    in_word = 1;
                    word_count++;
                }
            }
        }
    }

    printf("\n=============================================\n");
    printf("          Count Summary                     \n");
    printf("=============================================\n");
    printf("Total Lines:       %d\n", line_count);
    printf("Total Words:       %d\n", word_count);
    printf("Total Characters:  %d\n", char_count);
    printf("=============================================\n");
}

int main() {
    display_intro();

    printf("Please start typing your text now (end with CTRL+D):\n");

    // Process input from stdin
    count_words_lines_characters(stdin);

    // End of the program
    printf("Thank you for using the Retro C Word Count Tool!\n");
    return 0;
}