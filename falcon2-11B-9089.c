//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000

int main(int argc, char *argv[])
{
    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Could not open file %s\n", argv[1]);
        return 1;
    }

    char words[MAX_WORDS][1024];
    int num_words = 0;
    int num_chars = 0;

    while (fgets(words[num_words], sizeof(words[0]), file)!= NULL) {
        num_words++;
        num_chars += strlen(words[num_words]);
    }

    fclose(file);

    int *word_counts = malloc(num_words * sizeof(int));
    if (word_counts == NULL) {
        printf("Out of memory\n");
        return 1;
    }

    file = fopen(argv[1], "r");
    int i = 0;
    while (fgets(words[i], sizeof(words[0]), file)!= NULL) {
        word_counts[words[i][0] - 'a']++;
        i++;
    }

    fclose(file);

    for (int j = 0; j < 26; j++) {
        printf("%c: %d\n", j + 'a', word_counts[j]);
    }

    free(word_counts);
    return 0;
}