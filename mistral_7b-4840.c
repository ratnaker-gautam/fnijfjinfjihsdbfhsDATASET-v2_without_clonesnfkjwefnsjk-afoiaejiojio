//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1024 * 1024 // 1 MB
#define WORD_LENGTH 50

// Function to replace "kangaroo" with "hopping marsupial" in a funny way
void laugh_and_replace(char *line) {
    char *kangaroo = "kangaroo";
    char *hopping_marsupial = "hopping marsupial";
    size_t k_length = strlen(kangaroo);
    size_t hm_length = strlen(hopping_marsupial);

    if (strstr(line, kangaroo) != NULL) {
        size_t index = strcspn(line, kangaroo);
        size_t replace_length = hm_length - k_length;

        // Allocate memory for the new line with the replacement
        char *new_line = (char *) malloc((strlen(line) + replace_length) * sizeof(char));

        // Copy the prefix of the line before "kangaroo"
        strncpy(new_line, line, index);

        // Add the replacement and the suffix of the line after "kangaroo"
        strncat(new_line, hopping_marsupial, hm_length);
        strncat(new_line, line + (index + k_length), strlen(line) - (index + k_length));

        // Free memory for the old line and write the new line to the file
        free(line);
        fwrite(new_line, sizeof(char), strlen(new_line), stdout);

        // Laugh hysterically (for educational purposes only)
        printf("\033[1;31m%s\033[0m", "HA HA HA! WE REPLACED A KANGAROO WITH A HOPPING MARSUPIAL, Y'ALL!\n");

        // Reallocate memory for the new line and set it as the current line
        line = (char *) realloc(new_line, strlen(new_line) * sizeof(char) + 1);
        strcpy(line, new_line);
    } else {
        // If "kangaroo" is not found in the line, just write it to the file as is
        fwrite(line, sizeof(char), strlen(line), stdout);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while ((read = getline(&line, &len, file)) != -1) {
        laugh_and_replace(line);
    }

    if (line)
        free(line);
    fclose(file);

    return 0;
}