//Falcon-180B DATASET v1.0 Category: File handling ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 1000

typedef struct {
    char *line;
    int line_number;
} Line;

void read_file(FILE *file, Line lines[], int num_lines) {
    char line[MAX_LINE_LENGTH];
    int line_count = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (line_count >= num_lines) {
            printf("Too many lines in file.\n");
            exit(1);
        }

        lines[line_count].line = strdup(line);
        lines[line_count].line_number = line_count + 1;
        line_count++;
    }
}

void write_file(FILE *file, Line lines[], int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        fprintf(file, "%d: %s\n", lines[i].line_number, lines[i].line);
    }
}

void delete_file(FILE *file, Line lines[], int num_lines) {
    for (int i = 0; i < num_lines; i++) {
        free(lines[i].line);
    }
    free(lines);
}

void search_file(FILE *file, Line lines[], int num_lines, char *search_term) {
    char *line;
    int line_number = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_number++;

        for (int i = 0; i < num_lines; i++) {
            if (strstr(lines[i].line, search_term)!= NULL) {
                printf("%d: %s\n", line_number, lines[i].line);
            }
        }
    }
}

int main() {
    FILE *file;
    Line lines[MAX_NUM_LINES];
    int num_lines = 0;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("File not found.\n");
        return 1;
    }

    read_file(file, lines, MAX_NUM_LINES);
    fclose(file);

    printf("Enter a search term:\n");
    char search_term[MAX_LINE_LENGTH];
    fgets(search_term, MAX_LINE_LENGTH, stdin);
    search_term[strcspn(search_term, "\n")] = '\0';

    search_file(file, lines, num_lines, search_term);

    delete_file(file, lines, num_lines);

    return 0;
}