//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

void to_upper(char *str) {
    size_t i;

    for (i = 0; str[i]; i++)
        str[i] = toupper((unsigned char)str[i]);
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    size_t line_len = 0;
    size_t word_count = 0;
    size_t line_count = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    fp = fopen(argv[1], "r");
    if (!fp) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), fp)) {
        line_len = strlen(line);
        if (line_len > 0 && line[line_len - 1] == '\n')
            line[--line_len] = '\0';
        word_count += (size_t)strcspn(line, " \t\n") + 1;
        line_count++;

        to_upper(line);
        printf("Line %lu: %s\n", line_count, line);
        memset(line, 0, sizeof(line));
    }

    fclose(fp);

    printf("Number of words: %lu\n", word_count);
    printf("Number of lines: %lu\n", line_count + 1);

    return EXIT_SUCCESS;
}