//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_FILENAME 100
#define MAX_LINE_LENGTH 1024

void count_text_properties(const char *filename, int *lines, int *words, int *characters) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Oops! Could not open file %s\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        (*lines)++; // Incrementing line count
        for (int i = 0; line[i] != '\0'; i++) {
            (*characters)++; // Counting characters
            if (isspace(line[i]) || line[i] == '\n') {
                continue; // Skip spaces and newlines
            }
            if (i == 0 || isspace(line[i - 1]) || line[i - 1] == '\n') {
                (*words)++; // Incrementing word count
            }
        }
    }

    fclose(file);
}

void display_cheerful_output(int lines, int words, int characters) {
    printf("\n🎉 Hooray! Here are the magical numbers from your text! 🎉\n");
    printf("✏️ Lines: %d\n", lines);
    printf("📖 Words: %d\n", words);
    printf("🅰️ Characters: %d\n", characters);
    
    if (lines == 0 && words == 0 && characters == 0) {
        printf("Oh no! The file is empty! How sad! 😢\n");
    } else if (words < 10) {
        printf("That’s a small but cozy text! Perfect for a quick read! 📚\n");
    } else if (words < 50) {
        printf("A lovely short story! Just enough for tea time! 🍵\n");
    } else {
        printf("Wow! What a wonderful write-up. You must have a creative soul! 🌟\n");
    }
}

int main() {
    char filename[MAX_FILENAME];
    printf("📜 Welcome to the Text Processing Program! 📜\n");
    printf("Please enter the filename (with extension) you want to process: ");
    fgets(filename, sizeof(filename), stdin);
    
    // Remove the newline character if it's present
    size_t len = strlen(filename);
    if (len > 0 && filename[len - 1] == '\n') {
        filename[len - 1] = '\0';
    }
    
    int lines = 0, words = 0, characters = 0;

    count_text_properties(filename, &lines, &words, &characters);
    display_cheerful_output(lines, words, characters);

    printf("\n🌈 Thank you for using this program! Have a splendid day! 🌈\n");
    return 0;
}