//Falcon-180B DATASET v1.0 Category: File handling ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_NUM_LINES 10000

int main() {
    FILE *input_file = fopen("romeo_and_juliet.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    char *lines[MAX_NUM_LINES];
    int num_lines = 0;

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, input_file)!= NULL) {
        if (num_lines >= MAX_NUM_LINES) {
            printf("Error: too many lines in input file.\n");
            exit(1);
        }
        lines[num_lines] = strdup(line);
        num_lines++;
    }

    fclose(input_file);

    int num_words = 0;
    char *words[MAX_NUM_LINES];

    for (int i = 0; i < num_lines; i++) {
        char *token = strtok(lines[i], ",.?!;:\"'()[]{}<>");
        while (token!= NULL) {
            if (num_words >= MAX_NUM_LINES) {
                printf("Error: too many words in input file.\n");
                exit(1);
            }
            words[num_words] = token;
            num_words++;
            token = strtok(NULL, ",.?!;:\"'()[]{}<>");
        }
    }

    printf("Number of lines: %d\n", num_lines);
    printf("Number of words: %d\n", num_words);

    for (int i = 0; i < num_lines; i++) {
        printf("%s\n", lines[i]);
    }

    for (int i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
    }

    return 0;
}