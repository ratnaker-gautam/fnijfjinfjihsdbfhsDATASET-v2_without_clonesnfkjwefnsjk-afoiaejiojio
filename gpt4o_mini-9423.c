//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void* a, const void* b) {
    return ((WordCount*)b)->count - ((WordCount*)a)->count;
}

void to_lower_case(char* str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_valid_character(char c) {
    return (isalpha(c) || c == '\'' || c == '-'); // Allow alphabets, apostrophes and hyphens
}

void summarize_text(const char* text) {
    WordCount counter[MAX_WORDS] = {0};
    int total_words = 0;
    char word[MAX_WORD_LENGTH];
    
    const char* text_ptr = text;

    while (*text_ptr) {
        int i = 0;
        // Skip invalid characters
        while (*text_ptr && !is_valid_character(*text_ptr)) {
            text_ptr++;
        }

        while (*text_ptr && is_valid_character(*text_ptr) && i < MAX_WORD_LENGTH - 1) {
            word[i++] = *text_ptr++;
        }

        word[i] = '\0';

        // Process the word if not empty
        if (i > 0) {
            to_lower_case(word);
            int found = 0;

            for (int j = 0; j < total_words; j++) {
                if (strcmp(counter[j].word, word) == 0) {
                    counter[j].count++;
                    found = 1;
                    break;
                }
            }

            if (!found && total_words < MAX_WORDS) {
                strcpy(counter[total_words].word, word);
                counter[total_words].count = 1;
                total_words++;
            }
        }
    }

    qsort(counter, total_words, sizeof(WordCount), compare);

    printf("\n🌟 Happy Summary! 🌟\nHere are the most frequent words:\n");
    for (int i = 0; i < (total_words > 10 ? 10 : total_words); i++) {
        printf("%s: %d\n", counter[i].word, counter[i].count);
    }
}

int main() {
    char input_text[5000];

    printf("🎉 Welcome to the Happy Text Summarizer! 🎉\n\n");
    printf("Please enter the text you want to summarize (max 5000 characters):\n");

    if (fgets(input_text, sizeof(input_text), stdin) != NULL) {
        summarize_text(input_text);
    } else {
        printf("Oops! Something went wrong with reading your input. 😢\n");
    }

    printf("\n✨ Thank you for using our Summarizer! Have a wonderful day! ✨\n");
    return 0;
}