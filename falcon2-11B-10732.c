//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_LENGTH 100

typedef struct {
    char words[MAX_WORDS][MAX_LENGTH];
    int count[MAX_WORDS];
} SpamDetector;

void initialize_spam_detector(SpamDetector *detector) {
    for (int i = 0; i < MAX_WORDS; i++) {
        detector->count[i] = 0;
    }
}

int is_spam(SpamDetector *detector, const char *word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word, detector->words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void add_word_to_detector(SpamDetector *detector, const char *word) {
    int index = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word, detector->words[i]) == 0) {
            detector->count[i]++;
            return;
        }
        index++;
        if (index >= MAX_WORDS) {
            index = 0;
        }
    }

    detector->count[index]++;
}

void print_detector_stats(SpamDetector *detector) {
    for (int i = 0; i < MAX_WORDS; i++) {
        printf("%s: %d\n", detector->words[i], detector->count[i]);
    }
}

int main() {
    SpamDetector spam_detector;
    initialize_spam_detector(&spam_detector);

    add_word_to_detector(&spam_detector, "buy");
    add_word_to_detector(&spam_detector, "now");
    add_word_to_detector(&spam_detector, "viagra");
    add_word_to_detector(&spam_detector, "spam");

    print_detector_stats(&spam_detector);

    if (is_spam(&spam_detector, "viagra")) {
        printf("This message contains the word 'viagra' and is likely spam.\n");
    } else {
        printf("This message is not spam.\n");
    }

    return 0;
}