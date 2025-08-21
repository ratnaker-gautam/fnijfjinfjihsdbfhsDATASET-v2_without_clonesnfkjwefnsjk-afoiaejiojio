//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 10000

int is_spam(char* message) {
    int spam_score = 0;
    
    // check for spam words
    char* spam_words[] = {"FREE", "SPECIAL", "PROMOTION", "SALE", "OFFER", "DEAL"};
    int num_spam_words = sizeof(spam_words) / sizeof(spam_words[0]);
    for (int i = 0; i < num_spam_words; i++) {
        int word_index = strchr(message, spam_words[i]);
        if (word_index!= NULL) {
            spam_score++;
        }
    }
    
    // check for email addresses
    char* email_pattern = "\\b[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}\\b";
    char* email_index = strstr(message, email_pattern);
    if (email_index!= NULL) {
        spam_score++;
    }
    
    // check for special characters
    char* special_chars = "!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~";
    for (int i = 0; i < strlen(special_chars); i++) {
        int char_index = strchr(message, special_chars[i]);
        if (char_index!= NULL) {
            spam_score++;
        }
    }
    
    return spam_score;
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    printf("Enter a message: ");
    fgets(message, MAX_MESSAGE_LENGTH, stdin);
    
    int spam_score = is_spam(message);
    if (spam_score > 0) {
        printf("This message is likely spam with a score of %d.\n", spam_score);
    } else {
        printf("This message is not spam.\n");
    }
    
    return 0;
}