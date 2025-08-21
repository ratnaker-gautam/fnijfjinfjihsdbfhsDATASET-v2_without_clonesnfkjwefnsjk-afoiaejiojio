//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: accurate
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_NUM_SENTENCES 1000
#define MAX_WORD_LENGTH 50

struct sentence {
    char* words[MAX_SENTENCE_LENGTH];
    int num_words;
};

struct summary {
    int num_sentences;
    struct sentence sentences[MAX_NUM_SENTENCES];
};

void add_sentence(struct summary* summary, char* sentence) {
    int i = 0;
    char* word;
    char* delimiter = " ";
    char* token = strtok(sentence, delimiter);

    while (token!= NULL) {
        if (i >= MAX_SENTENCE_LENGTH) {
            break;
        }
        word = malloc(MAX_WORD_LENGTH * sizeof(char));
        strncpy(word, token, MAX_WORD_LENGTH);
        summary->sentences[summary->num_sentences].words[i] = word;
        i++;
        token = strtok(NULL, delimiter);
    }
    summary->sentences[summary->num_sentences].num_words = i;
    summary->num_sentences++;
}

void print_summary(struct summary summary) {
    int i, j;
    for (i = 0; i < summary.num_sentences; i++) {
        for (j = 0; j < summary.sentences[i].num_words; j++) {
            printf("%s ", summary.sentences[i].words[j]);
        }
        printf("\n");
    }
}

int main() {
    FILE* file;
    char ch;
    char sentence[MAX_SENTENCE_LENGTH];
    struct summary summary;

    summary.num_sentences = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        sentence[0] = '\0';
        while (ch!= '.' && ch!= '?' && ch!= '!') {
            strcat(sentence, " ");
            strcat(sentence, &ch);
            ch = fgetc(file);
        }
        add_sentence(&summary, sentence);
    }

    fclose(file);

    print_summary(summary);

    return 0;
}