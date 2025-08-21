//Falcon-180B DATASET v1.0 Category: File handling ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024

void count_words(FILE *file) {
    char line[MAX_LINE_SIZE];
    int word_count = 0;
    int char_count = 0;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char_count = 0;
        word_count += count_words_in_line(line, &char_count);
    }

    printf("Total number of words: %d\n", word_count);
    printf("Total number of characters: %d\n", char_count);
}

int count_words_in_line(char *line, int *char_count) {
    int word_count = 0;
    char *word;

    word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        word_count++;
        *char_count += strlen(word);
        word = strtok(NULL, ",.?!;:");
    }

    return word_count;
}

int main() {
    FILE *file;
    char filename[MAX_LINE_SIZE];

    printf("Enter filename: ");
    fgets(filename, MAX_LINE_SIZE, stdin);

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    count_words(file);

    fclose(file);

    return 0;
}