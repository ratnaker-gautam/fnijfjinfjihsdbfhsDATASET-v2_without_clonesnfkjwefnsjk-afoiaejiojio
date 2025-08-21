//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_INDENTATION 100

void removeExtraSpaces(char *line) {
    int i, j = 0;
    int foundSpace = 0;

    for (i = 0; line[i]; i++) {
        if (!isspace(line[i])) {
            line[j++] = line[i];
            foundSpace = 0;
        } else {
            if (!foundSpace) {
                line[j++] = ' ';
                foundSpace = 1;
            }
        }
    }
    line[j] = '\0';
}

void beautifyLine(char *line, int level) {
    char indentation[MAX_INDENTATION] = {0};
    
    for(int i = 0; i < level; i++)
        strncat(indentation, "    ", 4); // using four spaces for indentation
    
    char beautifiedLine[MAX_LINE_LENGTH] = {0};
    sprintf(beautifiedLine, "%s%s\n", indentation, line);
    printf("%s", beautifiedLine);
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Unable to open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int indentLevel = 0;

    while (fgets(line, sizeof(line), file)) {
        removeExtraSpaces(line);
        
        if (strstr(line, "{")) {
            beautifyLine(line, indentLevel);
            indentLevel++;
        } else if (strstr(line, "}")) {
            indentLevel--;
            beautifyLine(line, indentLevel);
        } else {
            beautifyLine(line, indentLevel);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    printf("The surreal dance of indents begins:\n");
    processFile(argv[1]);
    printf("The existential beauty of code has been revealed.\n");

    return EXIT_SUCCESS;
}