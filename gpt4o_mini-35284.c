//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

void count_file_contents(const char *filename, int *lines, int *words, int *chars);
void display_counts(int lines, int words, int chars);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("\n🎉 Welcome to the C Word Count Tool! 🎉\n");
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    int lines = 0, words = 0, chars = 0;

    count_file_contents(argv[1], &lines, &words, &chars);
    display_counts(lines, words, chars);

    return 0;
}

void count_file_contents(const char *filename, int *lines, int *words, int *chars) {
    FILE *file = fopen(filename, "r");

    if (!file) {
        fprintf(stderr, "😢 Oops! The file '%s' could not be opened. Please check the filename.\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        (*lines)++;
        (*chars) += strlen(line);

        int in_word = 0; 
        for (int i = 0; line[i] != '\0'; i++) {
            if (isspace(line[i])) {
                in_word = 0; // We're out of a word.
            } else if (in_word == 0) {
                in_word = 1; // We're in a new word!
                (*words)++;
            }
        }
    }

    fclose(file);
    printf("📄 Counted all contents from '%s'! 🎊\n", filename);
}

void display_counts(int lines, int words, int chars) {
    printf("\n🏁 Here is your analysis!\n");
    printf("🎈 Total Lines: %d\n", lines);
    printf("🎉 Total Words: %d\n", words);
    printf("💬 Total Characters: %d\n", chars);
    
    if (lines == 0) {
        printf("😅 No lines found! Empty file, huh? 😅\n");
    } else {
        printf("🔍 Fantastic! You've read through %d lines of awesomeness!\n", lines);
    }
    
    if (words == 0) {
        printf("🤭 It seems you've got no words! Maybe it’s a secret document? 🤭\n");
    } else {
        printf("💡 You came up with %d shiny words! Keep it up!\n", words);
    }
    
    if (chars == 0) {
        printf("🤔 No characters? That’s quite a mystery!\n");
    } else {
        printf("💖 That's %d characters, a lot of letters, symbols, and spaces!\n", chars);
    }

    printf("\n🎊 Thank you for using the C Word Count Tool! Have a wonderful day! 🎊\n");
}