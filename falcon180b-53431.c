//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

// Function to read a line from a file and store it in a buffer
int read_line(FILE *file, char *buffer, int max_length) {
    char c;
    int i = 0;

    while ((c = fgetc(file))!= EOF && i < max_length) {
        buffer[i++] = c;
    }

    buffer[i] = '\0';

    return i;
}

// Function to split a string into an array of strings using a delimiter
int split_string(char *str, char delimiter, char **tokens) {
    char *token;
    int num_tokens = 0;

    token = strtok(str, delimiter);
    while (token!= NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, delimiter);
    }

    return num_tokens;
}

// Function to read a CSV file and print its contents in a formatted manner
void read_csv_file(FILE *file) {
    char buffer[MAX_LINE_LENGTH];
    char *tokens[MAX_LINE_LENGTH];
    int num_tokens;

    while (fgets(buffer, MAX_LINE_LENGTH, file)!= NULL) {
        num_tokens = split_string(buffer, ',', tokens);
        for (int i = 0; i < num_tokens; i++) {
            printf("%s ", tokens[i]);
        }
        printf("\n");
    }
}

int main() {
    FILE *file = fopen("example.csv", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    read_csv_file(file);

    fclose(file);

    return 0;
}