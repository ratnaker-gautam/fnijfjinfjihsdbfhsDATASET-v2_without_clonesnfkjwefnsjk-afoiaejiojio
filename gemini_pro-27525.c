//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct LexiconEntry {
    char *word;
    int score;
} LexiconEntry;

typedef struct Lexicon {
    LexiconEntry *entries;
    int num_entries;
} Lexicon;

Lexicon *load_lexicon(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("fopen");
        return NULL;
    }

    Lexicon *lexicon = malloc(sizeof(Lexicon));
    if (!lexicon) {
        perror("malloc");
        fclose(fp);
        return NULL;
    }

    lexicon->entries = NULL;
    lexicon->num_entries = 0;

    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        char *word = strtok(line, " ");
        char *score = strtok(NULL, " ");
        if (!word || !score) {
            continue;
        }

        LexiconEntry *entry = malloc(sizeof(LexiconEntry));
        if (!entry) {
            perror("malloc");
            fclose(fp);
            free(lexicon);
            return NULL;
        }

        entry->word = strdup(word);
        entry->score = atoi(score);

        lexicon->entries = realloc(lexicon->entries, sizeof(LexiconEntry) * (lexicon->num_entries + 1));
        if (!lexicon->entries) {
            perror("realloc");
            fclose(fp);
            free(entry);
            free(lexicon);
            return NULL;
        }

        lexicon->entries[lexicon->num_entries] = *entry;
        lexicon->num_entries++;
    }

    fclose(fp);

    return lexicon;
}

int analyze_sentiment(const char *text, Lexicon *lexicon) {
    int score = 0;

    char *word = strtok((char *) text, " ");
    while (word) {
        for (int i = 0; i < lexicon->num_entries; i++) {
            if (!strcmp(word, lexicon->entries[i].word)) {
                score += lexicon->entries[i].score;
                break;
            }
        }

        word = strtok(NULL, " ");
    }

    return score;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <lexicon file> <text file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Lexicon *lexicon = load_lexicon(argv[1]);
    if (!lexicon) {
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[2], "r");
    if (!fp) {
        perror("fopen");
        free(lexicon);
        return EXIT_FAILURE;
    }

    char text[1024];
    while (fgets(text, sizeof(text), fp)) {
        int score = analyze_sentiment(text, lexicon);
        printf("%s: %d\n", text, score);
    }

    fclose(fp);
    free(lexicon);

    return EXIT_SUCCESS;
}