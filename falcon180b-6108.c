//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000000
#define BUFFER_SIZE 1024

typedef struct {
    char word[BUFFER_SIZE];
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void load_words(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char line[BUFFER_SIZE];
    while (fgets(line, BUFFER_SIZE, file)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

void classify_spam(char* message) {
    int i;
    int spam_score = 0;

    for (i = 0; i < num_words; i++) {
        int j;
        for (j = 0; j < strlen(message); j++) {
            if (tolower(message[j]) == tolower(words[i].word[0])) {
                int k;
                for (k = 0; k < strlen(words[i].word); k++) {
                    if (tolower(message[j+k])!= tolower(words[i].word[k])) {
                        break;
                    }
                }
                if (k == strlen(words[i].word)) {
                    spam_score += words[i].count;
                }
            }
        }
    }

    if (spam_score >= 5) {
        printf("Spam\n");
    } else {
        printf("Not spam\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <training_data> <message>\n", argv[0]);
        exit(1);
    }

    load_words(argv[1]);
    classify_spam(argv[2]);

    return 0;
}