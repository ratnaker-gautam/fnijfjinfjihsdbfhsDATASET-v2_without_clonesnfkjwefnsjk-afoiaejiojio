//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEYWORD_LENGTH 6
#define MAX_NUM_LENGTH 10

typedef struct {
    char keyword[KEYWORD_LENGTH];
    int number;
} Pattern;

void extract_number(const char *line, int *number) {
    int i, j, length;
    char number_str[MAX_NUM_LENGTH + 1];

    for (i = 0; i < strlen(line); i++) {
        if (isdigit(line[i])) {
            number_str[0] = '\0';
            j = i;
            length = 0;

            while (isdigit(line[j])) {
                number_str[length++] = line[j++];
            }

            number_str[length] = '\0';
            *number = atoi(number_str);
            break;
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1024];
    Pattern pattern = {"result", 0};

    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, pattern.keyword, KEYWORD_LENGTH) == 0) {
            extract_number(line, &pattern.number);
            printf("Found number: %d\n", pattern.number);
        }
    }

    fclose(file);
    return 0;
}