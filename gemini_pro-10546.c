//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORDS_PER_SENTENCE 100
#define MAX_WORD_LENGTH 100

typedef struct {
    char *words[MAX_WORDS_PER_SENTENCE];
    int num_words;
} sentence;

typedef struct {
    sentence sentences[MAX_SENTENCES];
    int num_sentences;
} text;

text *read_text(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    text *t = malloc(sizeof(text));
    if (t == NULL) {
        perror("Error allocating memory for text");
        fclose(fp);
        return NULL;
    }

    t->num_sentences = 0;

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        sentence *s = malloc(sizeof(sentence));
        if (s == NULL) {
            perror("Error allocating memory for sentence");
            fclose(fp);
            free(t);
            return NULL;
        }

        s->num_words = 0;

        char *word = strtok(line, " ");
        while (word != NULL) {
            s->words[s->num_words] = malloc(strlen(word) + 1);
            if (s->words[s->num_words] == NULL) {
                perror("Error allocating memory for word");
                fclose(fp);
                free(t);
                free(s);
                return NULL;
            }

            strcpy(s->words[s->num_words], word);
            s->num_words++;

            word = strtok(NULL, " ");
        }

        t->sentences[t->num_sentences] = *s;
        t->num_sentences++;

        free(s);
    }

    fclose(fp);

    return t;
}

void free_text(text *t) {
    for (int i = 0; i < t->num_sentences; i++) {
        for (int j = 0; j < t->sentences[i].num_words; j++) {
            free(t->sentences[i].words[j]);
        }
        free(&t->sentences[i]);
    }
    free(t);
}

void print_text(text *t) {
    for (int i = 0; i < t->num_sentences; i++) {
        for (int j = 0; j < t->sentences[i].num_words; j++) {
            printf("%s ", t->sentences[i].words[j]);
        }
        printf("\n");
    }
}

text *summarize_text(text *t, double ratio) {
    if (ratio <= 0 || ratio >= 1) {
        fprintf(stderr, "Error: ratio must be between 0 and 1\n");
        return NULL;
    }

    int num_sentences_to_keep = (int) (t->num_sentences * ratio);

    text *summary = malloc(sizeof(text));
    if (summary == NULL) {
        perror("Error allocating memory for summary");
        free_text(t);
        return NULL;
    }

    summary->num_sentences = num_sentences_to_keep;

    for (int i = 0; i < num_sentences_to_keep; i++) {
        summary->sentences[i] = t->sentences[i];
    }

    free_text(t);

    return summary;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <ratio>\n", argv[0]);
        return 1;
    }

    double ratio = atof(argv[2]);

    text *t = read_text(argv[1]);
    if (t == NULL) {
        return 1;
    }

    text *summary = summarize_text(t, ratio);
    if (summary == NULL) {
        return 1;
    }

    print_text(summary);

    free_text(summary);

    return 0;
}