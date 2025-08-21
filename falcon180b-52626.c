//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORDS 1000

char lines[MAX_LINE_LENGTH];
char words[MAX_WORDS][MAX_LINE_LENGTH];
int num_words = 0;

void read_line(FILE *file) {
    fgets(lines, MAX_LINE_LENGTH, file);
    lines[strcspn(lines, "\n")] = '\0';
}

void tokenize() {
    char *token = strtok(lines, ",.!?;:");
    int i = 0;
    while (token!= NULL) {
        strcpy(words[i], token);
        i++;
        if (i >= MAX_WORDS) {
            printf("Exceeded maximum number of words\n");
            exit(1);
        }
        token = strtok(NULL, ",.!?;:");
    }
    num_words = i;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(lines, MAX_LINE_LENGTH, file)!= NULL) {
        tokenize();
        for (int i = 0; i < num_words; i++) {
            printf("%s ", words[i]);
        }
        printf("\n");
    }

    fclose(file);
    return 0;
}