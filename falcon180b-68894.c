//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 500
#define MAX_SENTENCE_LENGTH 50

char *words[MAX_WORDS];
int num_words;

void load_words(char *filename) {
    FILE *file;
    char line[100];
    int i;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error loading words file.\n");
        exit(1);
    }

    num_words = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        line[strcspn(line, "\n")] = '\0';
        words[num_words++] = strdup(line);
    }

    fclose(file);
}

void generate_sentence(char *sentence, int length) {
    int i;

    for (i = 0; i < length; i++) {
        if (i == 0) {
            sentence[i] = toupper(words[rand() % num_words][0]);
        } else {
            sentence[i] = words[rand() % num_words][rand() % strlen(words[rand() % num_words])];
        }
    }

    sentence[length] = '\0';
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int i;

    srand(time(NULL));
    load_words("words.txt");

    for (i = 0; i < 10; i++) {
        generate_sentence(sentence, rand() % MAX_SENTENCE_LENGTH + 1);
        printf("%s\n", sentence);
    }

    return 0;
}