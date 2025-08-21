//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to remove leading and trailing whitespace from a string
void trim(char *str) {
    char *end = str + strlen(str) - 1;
    while (isspace(*end)) {
        *end-- = '\0';
    }
    while (isspace(*str)) {
        str++;
    }
}

// Function to split a string into words
int split(char *line, char *words[]) {
    int count = 0;
    char *word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        words[count++] = word;
        word = strtok(NULL, ",.?!;:");
        if (count >= MAX_LINE_LENGTH) {
            break;
        }
    }
    return count;
}

// Function to read a line from a file and split it into words
int read_line(FILE *file, char *line, char *words[]) {
    if (fgets(line, MAX_LINE_LENGTH, file) == NULL) {
        return 0;
    }
    return split(line, words);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Unable to open file '%s'\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char words[MAX_LINE_LENGTH];
    int count;

    while ((count = read_line(file, line, words)) > 0) {
        for (int i = 0; i < count; i++) {
            printf("%s ", words[i]);
        }
        printf("\n");
    }

    fclose(file);
    return 0;
}