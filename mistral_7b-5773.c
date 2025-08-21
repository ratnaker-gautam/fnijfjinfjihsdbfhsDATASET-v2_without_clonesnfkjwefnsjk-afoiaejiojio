//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIELDS 10
#define BUF_SIZE 256

void parse_csv_line(char *line, char **fields, int max_fields) {
    int num_fields = 0;
    char *field = NULL;
    char *token = strtok(line, ",");

    fields[num_fields] = token;

    while (num_fields < max_fields - 1 && token != NULL) {
        field = token;
        token = strtok(NULL, ",");
        num_fields++;
        fields[num_fields] = field;
    }

    if (token != NULL) {
        free(token);
    }

    fields[num_fields] = NULL;
}

int main(int argc, char **argv) {
    FILE *file;
    char *csv_lines[MAX_FIELDS];
    int num_lines = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening CSV file");
        return 1;
    }

    char line[BUF_SIZE];

    while (fgets(line, BUF_SIZE, file) != NULL) {
        parse_csv_line(line, csv_lines, MAX_FIELDS);

        int i;
        for (i = 0; csv_lines[i] != NULL; i++) {
            printf("%s\t", csv_lines[i]);
        }

        printf("\n");
        num_lines++;
    }

    fclose(file);

    return 0;
}