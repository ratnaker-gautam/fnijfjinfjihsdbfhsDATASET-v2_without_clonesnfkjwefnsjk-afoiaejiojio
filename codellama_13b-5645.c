//Code Llama-13B DATASET v1.0 Category: Text Summarizer ; Style: energetic
#include <stdio.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_SUMMARY_SENTENCES 10

struct sentence {
    char text[256];
    int length;
    int importance;
};

struct summary {
    struct sentence sentences[MAX_SUMMARY_SENTENCES];
    int num_sentences;
};

void summarize(char *text, struct summary *summary) {
    int i, j, k;
    char *token;
    struct sentence current_sentence;

    token = strtok(text, ".");

    while (token != NULL) {
        // Get the length of the sentence
        current_sentence.length = strlen(token);

        // Get the importance of the sentence
        current_sentence.importance = get_importance(token);

        // Add the sentence to the summary
        summary->sentences[summary->num_sentences] = current_sentence;
        summary->num_sentences++;

        // Get the next sentence
        token = strtok(NULL, ".");
    }
}

int get_importance(char *text) {
    int importance = 0;
    char *token;

    // Get the first word of the sentence
    token = strtok(text, " ");

    // Check if the first word is a keyword
    if (is_keyword(token)) {
        importance += 10;
    }

    // Check if the sentence contains a question
    if (contains_question(text)) {
        importance += 10;
    }

    return importance;
}

int is_keyword(char *word) {
    int i;
    char *keywords[] = {"the", "a", "an", "and", "or", "but", "not", "for", "of", "with"};

    for (i = 0; i < sizeof(keywords) / sizeof(char *); i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

int contains_question(char *text) {
    int i;
    char *question_mark[] = {"?", "?"};

    for (i = 0; i < sizeof(question_mark) / sizeof(char *); i++) {
        if (strstr(text, question_mark[i]) != NULL) {
            return 1;
        }
    }

    return 0;
}

int main() {
    char text[] = "The cat sat on the mat. The dog sat on the rug. The mouse sat on the couch. The cat purred. The dog barked. The mouse scurried. The cat sat on the mat again. The dog sat on the rug again. The mouse sat on the couch again.";
    struct summary summary;

    summarize(text, &summary);

    for (int i = 0; i < summary.num_sentences; i++) {
        printf("%s\n", summary.sentences[i].text);
    }

    return 0;
}