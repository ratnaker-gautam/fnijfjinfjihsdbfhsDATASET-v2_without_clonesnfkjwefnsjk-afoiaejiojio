//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50
#define WORD_LIST_SIZE (MAX_WORDS * sizeof(char[MAX_WORD_LEN]))

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

Word word_list[MAX_WORDS];
int num_words = 0;

bool is_spam(char *email, char *word) {
    int email_len = strlen(email);
    int word_len = strlen(word);

    // Check if word is a substring of email
    for (int i = 0; i < email_len - word_len + 1; i++) {
        int j;
        for (j = 0; j < word_len && email[i + j] == word[j]; j++);
        if (j == word_len) {
            word_list[num_words].count++;
            return true;
        }
    }

    return false;
}

void add_word(char *word) {
    if (num_words >= MAX_WORDS) {
        printf("Warning: Maximum number of words reached.\n");
        return;
    }

    strcpy(word_list[num_words].word, word);
    word_list[num_words].count = 1;
    num_words++;
}

int main() {
    char email[1024];
    char *token, *word;
    int spam_count = 0;

    printf("Enter an email message:\n");
    fgets(email, sizeof(email), stdin);

    // Tokenize email into words
    token = strtok(email, " .,\n\t");
    while (token != NULL) {
        add_word(token);
        token = strtok(NULL, " .,\n\t");
    }

    // Check for spam words
    for (int i = 0; i < num_words; i++) {
        if (word_list[i].count > 5) {
            printf("Warning: The word '%s' appears more than 5 times.\n", word_list[i].word);
            spam_count++;
        }
    }

    // Determine if email is spam based on word frequency
    if (spam_count > 10) {
        printf("This email is likely spam.\n");
    } else {
        printf("This email is likely not spam.\n");
    }

    return 0;
}