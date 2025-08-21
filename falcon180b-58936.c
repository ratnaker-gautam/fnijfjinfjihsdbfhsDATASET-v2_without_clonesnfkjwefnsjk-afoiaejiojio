//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define ALLOWED_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.-_~:/?#[]@!$&'()*+,;=%"

int is_allowed_character(char c) {
    char *allowed_chars = ALLOWED_CHARACTERS;
    while (*allowed_chars) {
        if (*allowed_chars == c) {
            return 1;
        }
        allowed_chars++;
    }
    return 0;
}

void sanitize_url(char *url) {
    int i = 0;
    while (url[i]!= '\0') {
        if (!is_allowed_character(url[i])) {
            url[i] = '%';
            i += sprintf(&url[i + 1], "%02X", url[i]);
        }
        i++;
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    char url[MAX_URL_LENGTH];
    while (fgets(url, MAX_URL_LENGTH, input_file)!= NULL) {
        sanitize_url(url);
        fprintf(output_file, "%s\n", url);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}