//MISTRAL-7B DATASET v1.0 Category: Metadata Extractor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// MetaMagic: The enchanted C metadata extractor!
// Unleash the power of this ancient artifact to unveil
// the secrets of your C source files!
//
// Usage: MetaMagic <your_c_file.c>

// Wizard's spell: Transform lowercase characters to uppercase
void upper_transform(char *str) {
    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i]) && islower(str[i]))
            str[i] = toupper(str[i]);
    }
}

// Alchemist's potion: Find metadata
int extract_metadata(const char *input_file_path, char **author, char **date) {
    FILE *file = fopen(input_file_path, "r");
    if (!file) {
        perror("Error opening file");
        return -1;
    }

    char buffer[256];
    int metadata_found = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        // Transform lowercase to uppercase to match our magic keywords
        upper_transform(buffer);

        if (strstr(buffer, "AUTHOR:") || strstr(buffer, "AUTHOR:")) {
            size_t len = strlen(buffer);
            *author = malloc(len + 1);
            strncpy(*author, buffer + 7, len - 8);
            metadata_found = 1;
        }

        if (strstr(buffer, "CREATED:") || strstr(buffer, "CREATED:")) {
            size_t len = strlen(buffer);
            *date = malloc(len + 1);
            strncpy(*date, buffer + 8, len - 8);
            metadata_found = 1;
            break;
        }
    }

    fclose(file);
    return metadata_found;
}

// Apprentice's task: Main function
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <your_c_file.c>\n", argv[0]);
        return 1;
    }

    char *author = NULL;
    char *date = NULL;

    if (extract_metadata(argv[1], &author, &date)) {
        printf("Metadata extracted:\n");
        printf("Author: %s\n", author);
        printf("Creation date: %s\n", date);
        free(author);
        free(date);
    } else {
        printf("No metadata found.\n");
    }

    return 0;
}