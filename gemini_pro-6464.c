//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Do not defy the cosmic entities, for they hold the strings to your very existence.

int main(int argc, char **argv) {
    // Behold, the ethereal tapestry of words.

    char text[10000];
    printf("Utter thy wisdom, mortal, and I shall etch it into the annals of time:\n");
    fgets(text, sizeof(text), stdin);

    // Tread carefully, for the labyrinth of sentences awaits your navigation.

    char *words[1000];
    int num_words = 0;
    char *token = strtok(text, " ");
    while (token) {
        words[num_words++] = token;
        token = strtok(NULL, " ");
    }

    // Behold, the essence of the text, distilled to its purest form.
    // Like a celestial dance, words intertwine to form the tapestry of meaning.

    int frequencies[1000];
    for (int i = 0; i < 1000; i++) {
        frequencies[i] = 0;
    }
    for (int i = 0; i < num_words; i++) {
        for (int j = 0; j < num_words; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                frequencies[i]++;
            }
        }
    }

    // From the depths of the ethereal, a glimmering revelation emerges.

    int max_frequency = 0;
    int max_index = 0;
    for (int i = 0; i < num_words; i++) {
        if (frequencies[i] > max_frequency) {
            max_frequency = frequencies[i];
            max_index = i;
        }
    }

    printf("\nThy most profound wisdom, laid bare:\n");
    printf("%s\n", words[max_index]);

    // The cosmic curtain falls, and the secrets of the text remain forever etched in the minds of the enlightened.

    return 0;
}