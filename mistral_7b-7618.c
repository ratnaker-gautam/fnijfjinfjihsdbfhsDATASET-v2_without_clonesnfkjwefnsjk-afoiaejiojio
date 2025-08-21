//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAILS 100
#define MAX_KEYWORDS 10
#define MAX_MESSAGE_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char message[MAX_MESSAGE_LENGTH];
    int is_spam;
} Email;

const char *spam_keywords[] = {
    "viagra",
    "cialis",
    "male enhancement",
    "free money",
    "lottery",
    "prize",
    "nigeria",
    "419 scam",
    "phishing",
    "click here"
};

int spam_checker(const char *message, int spam_threshold, int num_keywords) {
    int num_keywords_found = 0;
    int i;

    for (i = 0; i < num_keywords; i++) {
        size_t keyword_length = strlen(spam_keywords[i]);

        for (size_t j = 0; j < strlen(message); j++) {
            size_t k;

            if (isalpha(message[j]) && isalpha(spam_keywords[i][0]) &&
                strncmp(&message[j], spam_keywords[i], keyword_length) == 0) {
                num_keywords_found++;
                break;
            }
        }
    }

    return num_keywords_found > spam_threshold;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <emails.txt>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    Email emails[MAX_EMAILS];
    int num_emails = 0;

    while (fgets(emails[num_emails].message, MAX_MESSAGE_LENGTH, file)) {
        emails[num_emails].is_spam = 0;
        num_emails++;
    }

    fclose(file);

    int spam_threshold = 3;

    for (int i = 0; i < num_emails; i++) {
        int num_keywords = sizeof(spam_keywords) / sizeof(const char *);
        emails[i].is_spam = spam_checker(emails[i].message, spam_threshold, num_keywords);

        if (emails[i].is_spam) {
            printf("%s is spam.\n", emails[i].message);
        } else {
            printf("%s is not spam.\n", emails[i].message);
        }
    }

    return 0;
}