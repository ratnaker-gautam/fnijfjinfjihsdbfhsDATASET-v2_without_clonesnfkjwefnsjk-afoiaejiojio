//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: brave
#define BRAVE_SUMMARY_NO_PUNCTUATION  1
#define BRAVE_SUMMARY_REMOVE_STOPWORDS 2

typedef enum {
    FALSE,
    TRUE,
} boolean;

typedef struct {
    char **words;
    int num_words;
} word_list;

typedef struct {
    char *text;
    int num_chars;
} text;

char *stopwords[] = {
    "a",
    "an",
    "the",
    "and",
    "or",
    "but",
    "for",
    "nor",
    "with",
    "from",
    "to",
    "by",
    "of",
    "at",
    "in",
    "on",
    "over",
    "under",
    "near",
    "far",
    "up",
    "down",
    "left",
    "right",
};

int stopword_count = sizeof(stopwords) / sizeof(char *);

boolean is_stopword(char *word) {
    int i;

    for (i = 0; i < stopword_count; i++) {
        if (strcmp(word, stopwords[i]) == 0) {
            return TRUE;
        }
    }

    return FALSE;
}

word_list *tokenize_text(text *text) {
    word_list *word_list;
    char *start, *end;
    int i;

    word_list = malloc(sizeof(word_list));
    word_list->words = malloc(sizeof(char *) * text->num_chars);
    word_list->num_words = 0;

    start = text->text;

    while (*start != '\0') {
        while (*start != '\0' && isspace(*start)) {
            start++;
        }

        if (*start == '\0') {
            break;
        }

        end = start;

        while (*end != '\0' && !isspace(*end)) {
            end++;
        }

        word_list->words[word_list->num_words] = malloc(sizeof(char) * (end - start + 1));
        strncpy(word_list->words[word_list->num_words], start, end - start);
        word_list->words[word_list->num_words][end - start] = '\0';
        word_list->num_words++;

        start = end;
    }

    return word_list;
}

void remove_stopwords(word_list *word_list) {
    int i, j;

    for (i = 0; i < word_list->num_words; i++) {
        if (is_stopword(word_list->words[i])) {
            for (j = i + 1; j < word_list->num_words; j++) {
                word_list->words[j - 1] = word_list->words[j];
            }

            word_list->num_words--;
            i--;
        }
    }
}

void remove_punctuation(word_list *word_list) {
    int i, j;

    for (i = 0; i < word_list->num_words; i++) {
        for (j = 0; word_list->words[i][j] != '\0'; j++) {
            if (ispunct(word_list->words[i][j])) {
                word_list->words[i][j] = ' ';
            }
        }
    }
}

char *summarize_text(text *text, int options) {
    word_list *word_list;
    char *summary;
    int i, j;

    summary = malloc(sizeof(char) * text->num_chars);

    word_list = tokenize_text(text);

    if (options & BRAVE_SUMMARY_REMOVE_STOPWORDS) {
        remove_stopwords(word_list);
    }

    if (options & BRAVE_SUMMARY_NO_PUNCTUATION) {
        remove_punctuation(word_list);
    }

    for (i = 0; i < word_list->num_words; i++) {
        strcat(summary, word_list->words[i]);
        strcat(summary, " ");
    }

    for (i = 0; i < word_list->num_words; i++) {
        free(word_list->words[i]);
    }

    free(word_list->words);
    free(word_list);

    return summary;
}

int main() {
    text text;
    char *summary;

    text.text = "The quick brown fox jumped over the lazy dog.";
    text.num_chars = strlen(text.text) + 1;

    summary = summarize_text(&text, BRAVE_SUMMARY_NO_PUNCTUATION | BRAVE_SUMMARY_REMOVE_STOPWORDS);

    printf("%s\n", summary);

    free(summary);

    return 0;
}