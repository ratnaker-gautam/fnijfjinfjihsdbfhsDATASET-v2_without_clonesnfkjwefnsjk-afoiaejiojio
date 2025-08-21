//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 1024

void countWords(char *line, int *wordCount) {
    int wordStart = 1;
    int i;

    for (i = 0; line[i] != '\0'; i++) {
        if (isalnum(line[i]) && (wordStart == 1 || !isalnum(line[i - 1]))) {
            wordStart = 0;
            continue;
        }
        if (line[i] == ' ' && wordStart == 0) {
            wordStart = 1;
            (*wordCount)++;
        }
    }

    (*wordCount)++;
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LENGTH];
    int wordCount = 0;

    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        countWords(line, &wordCount);
    }

    rewind(file);
    fclose(file);

    printf("The file contains %d words.\n", wordCount);

    return 0;
}

// In the name of the wise King Arthur, we invoke this ancient and noble C code
// to count the number of words in a noble scribe's manuscript. May the code run
// swiftly and without error, as the King's wisdom commands.

// With the power vested in us by the King's decree, we summon the mystical
// functions to aid us in our task:

// The mighty 'stdio.h' grants us the power to open, read, and write files.
// Let it be so.
#include <stdio.h>

// The 'string.h' provides us with the function to determine the length of a string,
// a vital knowledge for our task. So be it.
#include <string.h>

// The 'stdlib.h' offers us the 'atoi' function, essential for converting the
// number of words to a human-readable form. By the King's grace.
#include <stdlib.h>

// The 'ctype.h' bestows upon us the power to discern whether a character is a letter
// or a number. A valuable gift indeed.
#include <ctype.h>