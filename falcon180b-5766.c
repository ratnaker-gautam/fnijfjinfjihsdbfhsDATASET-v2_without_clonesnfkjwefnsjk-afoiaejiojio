//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_NUM_SENTENCES 1000
#define MAX_WORD_LENGTH 20

typedef struct sentence {
    char words[MAX_SENTENCE_LENGTH][MAX_WORD_LENGTH];
    int num_words;
} sentence;

typedef struct paragraph {
    int num_sentences;
    sentence sentences[MAX_NUM_SENTENCES];
} paragraph;

void read_paragraph(paragraph *p) {
    char input[MAX_SENTENCE_LENGTH];
    int i = 0;
    int j = 0;

    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        if (i >= MAX_NUM_SENTENCES) {
            printf("Error: Maximum number of sentences reached.\n");
            exit(1);
        }

        int num_words = 0;
        sentence s;

        for (int k = 0; k < strlen(input); k++) {
            if (isspace(input[k]) || input[k] == '\n') {
                if (num_words == 0) {
                    continue;
                }

                s.words[num_words - 1][j] = '\0';
                j = 0;
                num_words++;
            } else if (num_words == MAX_WORD_LENGTH) {
                printf("Error: Maximum word length reached.\n");
                exit(1);
            } else {
                s.words[num_words][j++] = tolower(input[k]);
            }
        }

        if (num_words > 0) {
            s.words[num_words - 1][j] = '\0';
        }

        s.num_words = num_words;
        p->sentences[i++] = s;
    }
}

void summarize_paragraph(paragraph *p) {
    int i = 0;
    int j = 0;

    while (i < p->num_sentences) {
        int k = 0;

        while (j < p->sentences[i].num_words) {
            if (strlen(p->sentences[i].words[j]) > 0) {
                if (k == 0) {
                    printf("%s ", p->sentences[i].words[j]);
                }

                k++;
            }

            j++;
        }

        printf("\n");
        i++;
    }
}

int main() {
    paragraph p;

    read_paragraph(&p);
    summarize_paragraph(&p);

    return 0;
}