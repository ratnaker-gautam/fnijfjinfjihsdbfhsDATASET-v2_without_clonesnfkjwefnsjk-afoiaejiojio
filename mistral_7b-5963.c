//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to replace all occurrences of 'from' with 'to' in 'str'
void replace_all(char *str, const char *from, const char *to) {
    size_t len_from = strlen(from);
    size_t len_to = strlen(to);
    size_t pos = 0;
    char *new_str = malloc(strlen(str) + len_to - len_from);

    while ((pos = strcspn(str, from)) < strlen(str)) {
        strncpy(new_str, str, pos);
        strncat(new_str, to, len_to);
        str += pos + len_from;
    }

    strncat(new_str, str, strlen(str) - (strlen(str) - pos));

    free(str);
    strcpy(str, new_str);
}

int main(int argc, char *argv[]) {
    FILE *input_file, *output_file;
    char line[MAX_LINE_LENGTH];

    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (!input_file) {
        perror("Error opening input file");
        return 1;
    }

    output_file = fopen(argv[2], "w");
    if (!output_file) {
        perror("Error opening output file");
        fclose(input_file);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)) {
        replace_all(line, "sorry", "apology");
        fprintf(output_file, "%s", line);
    }

    fclose(input_file);
    fclose(output_file);

    printf("Text processed successfully!\n");
    return 0;
}