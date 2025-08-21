//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void surprise_animation() {
    const char *messages[] = {"Processing...", "Counting...", "Finalizing...", "Letting the cat out of the bag!"};
    for (int i = 0; i < 4; ++i) {
        printf("\r%s", messages[i]);
        fflush(stdout);
        for (int j = 0; j < 3; ++j) {
            putchar('.');
            fflush(stdout);
            usleep(500000); // Sleep for 0.5 seconds
        }
    }
}

int count_words(char *line) {
    int count = 0;
    char *token = strtok(line, " \n\t");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " \n\t");
    }
    return count;
}

void word_count_tool(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Whoops! Cannot open the file: %s\n", filename);
        return;
    }

    char line[1024];
    int total_words = 0, total_lines = 0, total_chars = 0;

    while (fgets(line, sizeof(line), file)) {
        total_lines++;
        total_chars += strlen(line);
        total_words += count_words(line);
    }

    fclose(file);

    surprise_animation();

    printf("\n\nAmazing! Here are the word count results:\n");
    printf("Total lines: %d\n", total_lines);
    printf("Total words: %d\n", total_words);
    printf("Total characters: %d\n", total_chars);
    printf("Thank you for using the Word Count Tool!\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Oops! You need to provide a filename as an argument.\n");
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    word_count_tool(argv[1]);
    
    // A small surprise message for the end
    printf("\n✨ Hope you have a fantastic day! ✨\n");

    return 0;
}