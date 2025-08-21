//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SPAM_WORDS 100
#define MAX_SPAM_CHECKS 10

typedef struct {
    char *word;
    int count;
} spam_word;

typedef struct {
    char *text;
    int num_spam_words;
    spam_word *spam_words;
} spam_check;

int compare_spam_words(const void *a, const void *b) {
    spam_word *wa = (spam_word *)a;
    spam_word *wb = (spam_word *)b;
    return strcmp(wa->word, wb->word);
}

int main() {
    char *spam_words[] = {
        "free", "money", "win", "prize", "click", "offer", "sale", "discount", "urgent", "limited time"
    };

    spam_check checks[MAX_SPAM_CHECKS];
    for (int i = 0; i < MAX_SPAM_CHECKS; i++) {
        checks[i].text = NULL;
        checks[i].num_spam_words = 0;
        checks[i].spam_words = NULL;
    }

    int num_checks = 0;
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        // Parse the input line and extract the text
        char *text = strtok(line, "\n");
        if (text == NULL) {
            continue;
        }

        // Create a new spam check for this text
        spam_check *check = &checks[num_checks++];
        check->text = strdup(text);

        // Count the number of spam words in the text
        int num_spam_words = 0;
        for (int i = 0; i < MAX_SPAM_WORDS; i++) {
            if (strstr(text, spam_words[i]) != NULL) {
                num_spam_words++;
            }
        }

        // Allocate memory for the spam words array
        check->spam_words = malloc(sizeof(spam_word) * num_spam_words);

        // Populate the spam words array
        int j = 0;
        for (int i = 0; i < MAX_SPAM_WORDS; i++) {
            if (strstr(text, spam_words[i]) != NULL) {
                check->spam_words[j].word = strdup(spam_words[i]);
                check->spam_words[j].count = 1;
                j++;
            }
        }

        // Sort the spam words array by word
        qsort(check->spam_words, num_spam_words, sizeof(spam_word), compare_spam_words);

        // Print the spam check results
        printf("Spam check %d: %s\n", num_checks, check->text);
        if (num_spam_words == 0) {
            printf("No spam words found.\n");
        } else {
            printf("%d spam words found:\n", num_spam_words);
            for (int i = 0; i < num_spam_words; i++) {
                printf("  %s: %d\n", check->spam_words[i].word, check->spam_words[i].count);
            }
        }
    }

    // Free the allocated memory
    for (int i = 0; i < num_checks; i++) {
        free(checks[i].text);
        free(checks[i].spam_words);
    }

    return 0;
}