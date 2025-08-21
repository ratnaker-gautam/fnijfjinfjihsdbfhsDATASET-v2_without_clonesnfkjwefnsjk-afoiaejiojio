//Falcon-180B DATASET v1.0 Category: Text processing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

char *words[MAX_WORDS];
int num_words = 0;

void add_word(char *word) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Too many words.\n");
        exit(1);
    }
    words[num_words] = strdup(word);
    num_words++;
}

int main() {
    char line[1024];
    char *word;
    int i;

    printf("Post-Apocalyptic Text Processing\n");
    printf("---------------------------------\n");

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Convert all characters to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line into words
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            add_word(word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    // Sort words alphabetically
    qsort(words, num_words, sizeof(char*), strcmp);

    // Print sorted words
    printf("\nSorted Words:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
    }

    // Free memory
    for (i = 0; i < num_words; i++) {
        free(words[i]);
    }
    return 0;
}