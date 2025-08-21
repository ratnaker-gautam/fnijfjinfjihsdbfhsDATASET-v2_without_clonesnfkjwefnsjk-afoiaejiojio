//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: active
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>

// function to calculate the spam score of an email message
float calculate_spam_score(char *message) {
    int words = 0;
    int sentences = 0;
    int exclamation_marks = 0;
    int question_marks = 0;
    int email_count = 0;
    
    // count the number of words, sentences, exclamation marks, question marks, and emails in the message
    for (int i = 0; message[i]!= '\0'; i++) {
        if (isalpha(message[i])) {
            words++;
        } else if (message[i] == '.' || message[i] == '!' || message[i] == '?') {
            sentences++;
        } else if (message[i] == '@') {
            email_count++;
        } else if (message[i] == '!') {
            exclamation_marks++;
        } else if (message[i] == '?') {
            question_marks++;
        }
    }
    
    // calculate the spam score based on the number of words, sentences, exclamation marks, question marks, and emails
    float spam_score = (float) words / 100.0 * 10.0 + sentences * 2.0 + exclamation_marks * 5.0 + question_marks * 3.0 + email_count * 10.0;
    
    return spam_score;
}

// function to detect spam emails
int detect_spam(char *message) {
    // calculate the spam score of the message
    float spam_score = calculate_spam_score(message);
    
    // if the spam score is greater than a certain threshold, the message is considered spam
    if (spam_score > 0.5) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char message[1000];
    
    // read the email message from standard input
    fgets(message, sizeof(message), stdin);
    
    // detect spam in the email message
    int is_spam = detect_spam(message);
    
    // if the email is spam, print a message indicating so
    if (is_spam == 1) {
        printf("This email is spam!\n");
    } else {
        printf("This email is not spam.\n");
    }
    
    return 0;
}