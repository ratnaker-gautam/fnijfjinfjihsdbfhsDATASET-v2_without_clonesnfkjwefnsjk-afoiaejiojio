//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define TABLE_SIZE 10001

typedef struct {
    char line[MAX_LINE_LENGTH];
    int hash;
} LineEntry;

int hash_func(const char *str) {
    int hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 31 + c */

    return hash % TABLE_SIZE;
}

void read_file(const char *input_file, LineEntry table[]) {
    FILE *fp = fopen(input_file, "r");
    char line[MAX_LINE_LENGTH];
    int index;

    if (!fp) {
        perror("Error opening file");
        return;
    }

    while (fgets(line, sizeof(line), fp)) {
        index = hash_func(line);
        strcpy(table[index].line, line);
        table[index].hash = index;
    }

    fclose(fp);
}

void write_unique_lines(const char *output_file, LineEntry table[]) {
    FILE *fp = fopen(output_file, "w");
    int i;

    if (!fp) {
        perror("Error opening output file");
        return;
    }

    for (i = 0; i < TABLE_SIZE; i++) {
        if (table[i].hash >= 0) {
            fprintf(fp, "%s", table[i].line);
        }
    }

    fclose(fp);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    LineEntry lines[TABLE_SIZE];

    read_file(argv[1], lines);
    write_unique_lines(argv[2], lines);

    return 0;
}