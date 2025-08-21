//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: puzzling
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct spam_word {
    char *word;
    int count;
} spam_word;

static spam_word spam_words[] = {
    { "cash", 0 },
    { "free", 0 },
    { "money", 0 },
    { "offer", 0 },
    { "prize", 0 },
    { "win", 0 },
};

static const int spam_word_count = sizeof(spam_words) / sizeof(spam_word);

bool is_spam(const char *message) {
    char *words;
    bool found_spam = false;
    
    while ((words = strtok(message, " ,.!?")) != NULL) {
        for (int i = 0; i < spam_word_count; i++) {
            if (strcmp(words, spam_words[i].word) == 0) {
                spam_words[i].count++;
                if (spam_words[i].count >= 3) {
                    found_spam = true;
                    break;
                }
                break;
            }
        }
        
        message = NULL;
    }
    
    for (int i = 0; i < spam_word_count; i++) {
        spam_words[i].count = 0;
    }
    
    return found_spam;
}

int main() {
    char message[1024];
    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);
    if (is_spam(message)) {
        printf("This message is spam.\n");
    } else {
        printf("This message is not spam.\n");
    }
    return 0;
}