//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CHAR 128
#define LINE_LENGTH 256

typedef struct char_freq {
    char key;
    int count;
} char_freq;

void read_file(const char *filename, char_freq *freq_table, int *num_chars) {
    FILE *file = fopen(filename, "r");
    char line[LINE_LENGTH];
    char c;

    if (!file) {
        printf("Error: could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    *num_chars = 0;
    memset(freq_table, 0, sizeof(char_freq) * MAX_CHAR);

    while (fgets(line, LINE_LENGTH, file)) {
        int i;
        for (i = 0; i < strlen(line); i++) {
            if (isalnum(line[i])) {
                freq_table[tolower(line[i])].count++;
                (*num_chars)++;
            }
        }
    }

    fclose(file);
}

void print_table(char_freq *freq_table, int num_chars) {
    printf("\n%-10s %s\n", "Character", "Frequency");

    for (int i = 0; i < MAX_CHAR; i++) {
        if (freq_table[i].count > 0) {
            printf("%-10c %5d\n", i, freq_table[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char_freq freq_table[MAX_CHAR];
    int num_chars;

    read_file(argv[1], freq_table, &num_chars);
    print_table(freq_table, num_chars);

    return EXIT_SUCCESS;
}