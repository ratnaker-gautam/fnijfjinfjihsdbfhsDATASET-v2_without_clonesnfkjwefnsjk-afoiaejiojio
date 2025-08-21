//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

struct word_count {
    char word[50];
    int count;
};

int main() {
    FILE *file;
    char line[100];
    char word[50];
    int count = 0;
    struct word_count words[MAX_WORDS];

    // Open file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            // Check if word is already in array
            int i;
            for (i = 0; i < count; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    // Word found, increment count
                    words[i].count++;
                    break;
                }
            }
            // Word not found, add to array
            if (i == count) {
                strcpy(words[count].word, token);
                words[count].count = 1;
                count++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    // Sort array by count
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (words[i].count < words[j].count) {
                struct word_count temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print results
    printf("Word\tCount\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    // Close file
    fclose(file);

    return 0;
}