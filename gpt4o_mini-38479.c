//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100

void read_csv_file(const char *filename);
void parse_line(char *line);

int main() {
    const char *filename = "data.csv";
    printf("Ready to read from the CSV file: %s\n", filename);
    read_csv_file(filename);
    return 0;
}

void read_csv_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "SHOCKING ERROR: Could not open file %s!\n", filename);
        exit(EXIT_FAILURE);
    }
  
    char line[MAX_LINE_LENGTH];
    int line_number = 0;

    while (fgets(line, sizeof(line), file)) {
        line_number++;
        printf("Processing line %d: %s", line_number, line);
        parse_line(line);
    }

    if (ferror(file)) {
        fprintf(stderr, "SHOCK ALERT: Error reading file!\n");
    }

    fclose(file);
    printf("Finished reading the CSV file. Wow, that was intense!\n");
}

void parse_line(char *line) {
    char *tokens[MAX_TOKENS];
    int token_count = 0;

    char *token = strtok(line, ",");
    while (token != NULL && token_count < MAX_TOKENS) {
        tokens[token_count++] = token; 
        token = strtok(NULL, ",");
    }
    
    printf("SHOCKING PARESE RESULT:\n");
    for (int i = 0; i < token_count; i++) {
        printf("Token[%d]: %s\n", i, tokens[i]);
    }

    if (token_count == MAX_TOKENS) {
        printf("WARNING: Maximum token count reached! Some data may not have been processed!\n");
    }

    printf("Astonished by the data processed. It is complete madness!\n");
}