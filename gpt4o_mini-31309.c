//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 50

char** parse_csv_line(const char* line, int* num_fields) {
    char** fields = malloc(MAX_FIELDS * sizeof(char*));
    char* line_copy = strdup(line);
    char* token = strtok(line_copy, ",");
    int count = 0;

    while (token != NULL && count < MAX_FIELDS) {
        fields[count] = strdup(token);
        count++;
        token = strtok(NULL, ",");
    }
    
    *num_fields = count;
    free(line_copy);
    return fields;
}

void free_parsed_fields(char** fields, int num_fields) {
    for (int i = 0; i < num_fields; i++) {
        free(fields[i]);
    }
    free(fields);
}

void read_csv(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;

    while (fgets(line, sizeof(line), file)) {
        int num_fields = 0;
        char** fields = parse_csv_line(line, &num_fields);
        
        printf("Line %d: ", line_number);
        
        for (int i = 0; i < num_fields; i++) {
            printf("[%s] ", fields[i]);
        }
        printf("\n");

        free_parsed_fields(fields, num_fields);
        line_number++;
    }

    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    read_csv(argv[1]);
    return EXIT_SUCCESS;
}