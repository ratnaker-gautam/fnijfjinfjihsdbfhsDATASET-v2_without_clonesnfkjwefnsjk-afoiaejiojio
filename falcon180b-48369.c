//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

// Function to split a string into tokens
int split(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *token = strtok(line, ",");

    while (token!= NULL && count < max_tokens) {
        tokens[count] = token;
        count++;
        token = strtok(NULL, ",");
    }

    return count;
}

// Function to read a CSV file and print its contents
void read_csv(FILE *file) {
    char line[MAX_LINE_SIZE];
    char *tokens[MAX_LINE_SIZE / 2]; // Assume each token is at most half the line size
    int num_tokens;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        num_tokens = split(line, tokens, sizeof(tokens) / sizeof(tokens[0]));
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
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    read_csv(file);

    fclose(file);
    return 0;
}