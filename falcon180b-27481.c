//Falcon-180B DATASET v1.0 Category: Error handling ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main(int argc, char **argv) {
    FILE *input_file;
    char *filename = argv[1];
    char line[MAX_LINE_LENGTH];
    char *word;
    int count = 0;
    int max_word_length = 0;
    int max_count = 0;

    if (argc!= 2) {
        printf("Error: Invalid number of arguments\n");
        return 1;
    }

    input_file = fopen(filename, "r");

    if (input_file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        word = strtok(line, " ");
        while (word!= NULL) {
            int word_length = strlen(word);
            if (word_length > max_word_length) {
                max_word_length = word_length;
            }
            if (count > max_count) {
                max_count = count;
            }
            count++;
            word = strtok(NULL, " ");
        }
    }

    printf("Longest word has %d characters: ", max_word_length);
    rewind(input_file);
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        word = strtok(line, " ");
        while (word!= NULL) {
            int word_length = strlen(word);
            if (word_length == max_word_length) {
                printf("%s ", word);
            }
            word = strtok(NULL, " ");
        }
        printf("\n");
    }

    fclose(input_file);
    return 0;
}