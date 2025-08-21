//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000 // maximum number of words to store
#define WORD_LENGTH 20 // maximum length of a word

struct word {
    char text[WORD_LENGTH + 1]; // +1 for null terminator
    int frequency;
};

int compare_words(const void *a, const void *b) {
    struct word *word_a = (struct word *) a;
    struct word *word_b = (struct word *) b;
    return strcmp(word_a->text, word_b->text);
}

int main() {
    FILE *file;
    char line[100];
    char *word;
    struct word words[MAX_WORDS];
    int num_words = 0;
    int i;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].text) == 0) {
                    words[i].frequency++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: maximum number of words reached.\n");
                    fclose(file);
                    return 1;
                }
                strncpy(words[num_words].text, word, WORD_LENGTH);
                words[num_words].text[WORD_LENGTH] = '\0';
                words[num_words].frequency = 1;
                num_words++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(struct word), compare_words);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].text, words[i].frequency);
    }

    return 0;
}