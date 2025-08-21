//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 1000
#define MAX_WORD_COUNT 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    // Open the ebook file
    FILE *ebook = fopen("ebook.txt", "r");
    if (ebook == NULL) {
        printf("Error opening ebook file\n");
        return 1;
    }

    // Initialize the word count array
    WordCount word_counts[MAX_WORD_COUNT];
    memset(word_counts, 0, sizeof(WordCount) * MAX_WORD_COUNT);

    // Read the ebook file and count the frequency of each word
    char word[MAX_WORD_LENGTH];
    while (fscanf(ebook, "%s", word)!= EOF) {
        int index = 0;
        while (index < MAX_WORD_COUNT && word_counts[index].count > 0) {
            index++;
        }
        if (index < MAX_WORD_COUNT) {
            strcpy(word_counts[index].word, word);
            word_counts[index].count = 1;
        } else {
            printf("Word count array full\n");
        }
    }

    // Sort the word count array by frequency
    for (int i = 0; i < MAX_WORD_COUNT - 1; i++) {
        for (int j = i + 1; j < MAX_WORD_COUNT; j++) {
            if (word_counts[j].count > word_counts[i].count) {
                WordCount temp = word_counts[i];
                word_counts[i] = word_counts[j];
                word_counts[j] = temp;
            }
        }
    }

    // Print the word count array
    printf("Word\tCount\n");
    for (int i = 0; i < MAX_WORD_COUNT; i++) {
        if (word_counts[i].count > 0) {
            printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    // Close the ebook file
    fclose(ebook);

    return 0;
}