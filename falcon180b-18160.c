//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_CONSPIRACY_LENGTH 50

typedef struct {
    char *word;
    int length;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void generate_conspiracy_theory(int length) {
    char theory[MAX_CONSPIRACY_LENGTH];
    int i, j;

    for (i = 0; i < length; i++) {
        j = rand() % num_words;
        strncat(theory, words[j].word, strlen(words[j].word));
        if (i < length - 1) {
            strncat(theory, " ", 1);
        }
    }

    printf("Conspiracy Theory: %s\n", theory);
}

void load_words(char *filename) {
    FILE *file;
    char line[100];
    char *word;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words.\n");
                exit(1);
            }
            words[num_words].word = strdup(word);
            words[num_words].length = strlen(word);
            num_words++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

int main() {
    srand(time(NULL));

    load_words("words.txt");

    int length;
    while (1) {
        printf("Enter the length of the conspiracy theory: ");
        scanf("%d", &length);

        if (length <= 0 || length > MAX_CONSPIRACY_LENGTH) {
            printf("Error: invalid length.\n");
        } else {
            generate_conspiracy_theory(length);
            break;
        }
    }

    return 0;
}