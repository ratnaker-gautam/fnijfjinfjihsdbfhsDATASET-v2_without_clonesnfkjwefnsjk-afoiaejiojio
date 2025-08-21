//Falcon-180B DATASET v1.0 Category: Text processing ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'.\n", argv[1]);
        return 2;
    }

    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[26] = {0};  // Assuming 26 letters in the alphabet

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *p = strtok(line, ",.!?;:\"'");
        while (p!= NULL) {
            if (strlen(p) > 0) {
                int letterCount = 0;
                char c = tolower(p[0]);
                if (c >= 'a' && c <= 'z') {
                    letterCount = 1;
                } else if (c >= 'a' && c <= 'z') {
                    letterCount = 2;
                } else {
                    letterCount = 3;
                }
                for (int i = 1; i < strlen(p); i++) {
                    c = tolower(p[i]);
                    if (c >= 'a' && c <= 'z') {
                        letterCount++;
                    } else if (c >= 'a' && c <= 'z') {
                        letterCount += 2;
                    } else {
                        letterCount += 3;
                    }
                }
                int index = c - 'a';
                words[index].count += letterCount;
            }
            p = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    printf("Word count by letter:\n");
    for (int i = 0; i < 26; i++) {
        if (words[i].count > 0) {
            printf("Words starting with '%c': %d\n", 'a' + i, words[i].count);
        }
    }

    return 0;
}