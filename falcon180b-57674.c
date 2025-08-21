//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int words = 0, characters = 0, sentences = 0;
    int in_word = 0;

    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int i;

        for (i = 0; i < strlen(line); i++) {
            if (line[i] == '.' || line[i] == '!' || line[i] == '?') {
                sentences++;
            }

            if (isalpha(line[i])) {
                in_word = 1;
            } else if (in_word) {
                in_word = 0;
                words++;
            }
        }

        characters += strlen(line);
    }

    printf("Words: %d\n", words);
    printf("Characters: %d\n", characters);
    printf("Sentences: %d\n", sentences);

    fclose(file);
    return 0;
}