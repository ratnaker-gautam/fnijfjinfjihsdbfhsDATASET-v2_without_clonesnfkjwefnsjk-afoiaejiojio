//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LEN 256
#define MAX_LINE_LEN 1024

typedef struct {
    char word[MAX_WORD_LEN];
    int frequency;
} WordFrequency;

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        fprintf(stderr, "Error: unable to open file %s\n", argv[1]);
        return 1;
    }

    // Initialize word frequency map
    WordFrequency map[256];
    memset(map, 0, sizeof(map));

    // Read file line by line and count word frequency
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, fp)) {
        char *word = strtok(line, " \n");
        while (word != NULL) {
            // Look for word in map
            int index = hash(word);
            while (map[index].word[0] != '\0') {
                if (strcmp(map[index].word, word) == 0) {
                    map[index].frequency++;
                    break;
                }
                index = (index + 1) % 256;
            }

            // If word not found in map, add it
            if (map[index].word[0] == '\0') {
                strcpy(map[index].word, word);
                map[index].frequency = 1;
            }

            word = strtok(NULL, " \n");
        }
    }

    // Print word frequency map
    for (int i = 0; i < 256; i++) {
        if (map[i].word[0] != '\0') {
            printf("%s: %d\n", map[i].word, map[i].frequency);
        }
    }

    fclose(fp);
    return 0;
}

int hash(char *word) {
    int hash = 0;
    for (int i = 0; word[i] != '\0'; i++) {
        hash = (hash * 31 + word[i]) % 256;
    }
    return hash;
}