//Falcon-180B DATASET v1.0 Category: Recursive ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    char *text;
    int line_number;
} Line;

void print_line(Line *line) {
    printf("%d: %s\n", line->line_number, line->text);
}

Line *read_line(FILE *file) {
    Line *line = malloc(sizeof(Line));
    line->text = malloc(MAX_LINE_LENGTH);
    fgets(line->text, MAX_LINE_LENGTH, file);
    line->line_number = 1;
    return line;
}

char *remove_whitespace(char *str) {
    char *result = malloc(strlen(str) - 1);
    int i, j;
    for (i = 0, j = 0; str[i]; i++) {
        if (!isspace(str[i])) {
            result[j++] = str[i];
        }
    }
    result[j] = '\0';
    return result;
}

int count_words(char *str) {
    int count = 0;
    char *word = strtok(str, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

void analyze_file(FILE *file) {
    Line *line = read_line(file);
    char *text = remove_whitespace(line->text);
    int word_count = count_words(text);
    printf("Total number of words: %d\n", word_count);
    free(text);
    free(line->text);
    free(line);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    analyze_file(file);
    fclose(file);
    return 0;
}