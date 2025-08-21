//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINES 100
#define WORD_LENGTH 50
#define DELIM " \t\r\n\f,"

typedef struct {
    char *line;
    int num_words;
    char **words;
} line_t;

line_t lines[MAX_LINES];
int total_words = 0;

bool is_delimiter(char c) {
    return (strchr(DELIM, c) != NULL);
}

int count_words(char *line) {
    int count = 0;
    char *word = strtok(line, DELIM);
    while (word != NULL) {
        count++;
        word = strtok(NULL, DELIM);
    }
    return count;
}

void process_line(char *line) {
    int num_words = count_words(line);
    line_t *line_ptr = &lines[total_words];
    line_ptr->num_words = num_words;

    line_ptr->words = (char **)malloc((num_words + 1) * sizeof(char *));
    int i;
    for (i = 0; i <= num_words; i++) {
        if (i < num_words) {
            line_ptr->words[i] = strdup(line);
            line = strtok(NULL, DELIM);
        } else {
            line_ptr->words[i] = NULL;
        }
    }

    total_words++;
}

int main() {
    FILE *fp;
    char line[WORD_LENGTH];
    int line_num = 0;

    fp = fopen("example.txt", "r");
    if (fp == NULL) {
        printf("Unable to open file\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        process_line(line);
        printf("Line %d has %d words:\n", line_num + 1, lines[line_num].num_words);
        int i;
        for (i = 0; lines[line_num].words[i] != NULL; i++) {
            printf("%s ", lines[line_num].words[i]);
        }
        printf("\n");
        line_num++;
    }

    fclose(fp);

    for (int i = 0; i < total_words; i++) {
        free(lines[i].line);
        for (int j = 0; lines[i].words[j] != NULL; j++) {
            free(lines[i].words[j]);
        }
        free(lines[i].words);
    }

    free(lines);

    printf("Total number of words in the file: %d\n", total_words);

    return 0;
}