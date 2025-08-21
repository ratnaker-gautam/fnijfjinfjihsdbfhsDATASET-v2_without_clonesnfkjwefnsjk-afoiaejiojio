//Falcon2-11B DATASET v1.0 Category: Text processing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }

    int num_lines = 0;
    int num_chars = 0;
    char ch;
    while ((ch = fgetc(file))!= EOF) {
        num_chars++;
        if (ch == '\n') {
            num_lines++;
        }
    }

    fclose(file);

    char *alphabet = "abcdefghijklmnopqrstuvwxyz";
    int num_alphabet = strlen(alphabet);
    int num_occurrences[26] = {0};

    file = fopen("input.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            int index = ch - 'a';
            if (index < 0 || index >= num_alphabet) {
                fprintf(stderr, "Error: invalid character %c\n", ch);
                exit(1);
            }
            num_occurrences[index]++;
        }
    }

    fclose(file);

    printf("Number of lines: %d\n", num_lines);
    printf("Number of characters: %d\n", num_chars);
    printf("Letter occurrences:\n");
    for (int i = 0; i < num_alphabet; i++) {
        printf("%c: %d\n", alphabet[i], num_occurrences[i]);
    }

    return 0;
}