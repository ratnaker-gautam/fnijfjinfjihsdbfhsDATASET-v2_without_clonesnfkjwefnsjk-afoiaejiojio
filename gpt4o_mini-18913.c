//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void print_field(char *field) {
    printf("%s", field);
}

void parse_csv_line(char *line) {
    char *fields[MAX_FIELDS];
    int count = 0;

    char *token = strtok(line, ",");
    while (token != NULL && count < MAX_FIELDS) {
        fields[count++] = token;
        token = strtok(NULL, ",");
    }

    for (int i = 0; i < count; i++) {
        print_field(fields[i]);
        if (i < count - 1) {
            printf("\t");
        }
    }
    printf("\n");
}

void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\n")] = 0; // Remove newline character
        parse_csv_line(line);
    }

    fclose(file);
}

void usage(const char *program_name) {
    printf("Usage: %s <filename.csv>\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    read_csv(argv[1]);
    return EXIT_SUCCESS;
}