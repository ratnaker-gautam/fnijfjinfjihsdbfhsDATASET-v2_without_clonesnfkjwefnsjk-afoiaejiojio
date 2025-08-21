//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_FILE_SIZE 1000000

int word_count = 0;

void count_word(char *word) {
    if (strlen(word) > 0 && strlen(word) <= MAX_WORD_LENGTH) {
        word_count++;
    }
}

void process_line(char *line) {
    char *word = strtok(line, " \t\n\r\f\v,.?!:;\"'");
    while (word!= NULL) {
        count_word(word);
        word = strtok(NULL, " \t\n\r\f\v,.?!:;\"'");
    }
}

void process_file(FILE *file) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        process_line(line);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        exit(2);
    }

    process_file(file);

    printf("Total word count: %d\n", word_count);

    fclose(file);
    return 0;
}