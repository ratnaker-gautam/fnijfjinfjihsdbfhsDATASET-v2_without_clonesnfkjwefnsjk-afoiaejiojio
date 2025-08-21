//Falcon-180B DATASET v1.0 Category: Text processing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 1000

typedef struct {
    char *text;
    int length;
} Line;

int main() {
    FILE *file;
    Line lines[MAX_LINES];
    int num_lines = 0;
    char buffer[MAX_LINE_LENGTH];
    char *token;

    // Open file for reading
    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    // Read file into memory
    while (fgets(buffer, MAX_LINE_LENGTH, file)!= NULL) {
        if (num_lines >= MAX_LINES) {
            printf("Error: File is too large.\n");
            fclose(file);
            return 1;
        }
        lines[num_lines].text = strdup(buffer);
        lines[num_lines].length = strlen(buffer);
        num_lines++;
    }
    fclose(file);

    // Process text
    char *output = malloc(MAX_LINE_LENGTH * num_lines);
    int output_index = 0;
    for (int i = 0; i < num_lines; i++) {
        token = strtok(lines[i].text, ",\n");
        while (token!= NULL) {
            strcat(output, token);
            strcat(output, " ");
            token = strtok(NULL, ",\n");
        }
        strcat(output, "\n");
        output_index += strlen(output);
    }

    // Print output
    printf("%s", output);

    free(output);
    for (int i = 0; i < num_lines; i++) {
        free(lines[i].text);
    }

    return 0;
}