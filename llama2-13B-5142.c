//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MIN_WORD_LENGTH 3

struct word {
    char *text;
    int count;
};

struct phrase {
    char *text;
    int count;
    struct word *words;
};

int main() {
    char *text = "The quick brown fox jumps over the lazy dog.";
    char *words[5];
    struct phrase phrases[5];
    int i, j, k;

    // Tokenize the text into individual words
    for (i = 0; i < strlen(text); i++) {
        if (isspace(text[i])) {
            continue;
        }
        words[j] = text + i;
        j++;
    }

    // Initialize the phrase array
    for (i = 0; i < 5; i++) {
        phrases[i].text = "";
        phrases[i].count = 0;
        phrases[i].words = NULL;
    }

    // Group the words into phrases
    for (i = 0; i < j; i++) {
        for (k = 0; k < 5; k++) {
            if (strstr(words[i], phrases[k].text) != NULL) {
                phrases[k].count++;
                phrases[k].words = realloc(phrases[k].words, (phrases[k].count + 1) * sizeof(struct word));
                phrases[k].words[phrases[k].count - 1].text = words[i];
                phrases[k].words[phrases[k].count - 1].count = 1;
                break;
            }
        }
    }

    // Print the phrases and their frequencies
    for (i = 0; i < 5; i++) {
        printf("%s: %d\n", phrases[i].text, phrases[i].count);
    }

    return 0;
}