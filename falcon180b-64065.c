//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

// Function to split a string into tokens
int split(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *token;
    char *context = line;

    // Loop through the line and split it into tokens
    while ((token = strtok(context, ","))) {
        if (count >= max_tokens) {
            printf("Error: Too many tokens in line.\n");
            return -1;
        }
        tokens[count++] = token;
        context = NULL;
    }

    return count;
}

// Function to read a CSV file and print its contents
void read_csv(FILE *file) {
    char line[MAX_LINE_SIZE];
    char *tokens[MAX_LINE_SIZE];
    int num_tokens;

    // Loop through the file and print each line
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        num_tokens = split(line, tokens, MAX_LINE_SIZE);
        if (num_tokens <= 0) {
            continue;
        }

        // Print the tokens for the current line
        for (int i = 0; i < num_tokens; i++) {
            printf("%s ", tokens[i]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    read_csv(file);

    fclose(file);
    return 0;
}