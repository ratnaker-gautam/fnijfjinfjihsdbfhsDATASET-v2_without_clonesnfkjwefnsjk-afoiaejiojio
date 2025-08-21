//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_MESSAGE_LENGTH 1000
#define MAX_EMAIL_LENGTH 100

int main()
{
    char message[MAX_MESSAGE_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    
    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);
    
    printf("Enter an email: ");
    fgets(email, sizeof(email), stdin);
    
    if (strlen(message) > MAX_MESSAGE_LENGTH || strlen(email) > MAX_EMAIL_LENGTH) {
        printf("Message or email is too long.\n");
        return 1;
    }
    
    int spam_score = 0;
    
    // Check for spam words
    char *spam_words[] = {
        "buy now", "free trial", "click here", "act now", "limited time offer", "get rich quick",
        "earn money fast", "work from home", "make money online", "win big prizes"
    };
    
    for (int i = 0; i < sizeof(spam_words) / sizeof(spam_words[0]); i++) {
        if (strstr(message, spam_words[i])!= NULL) {
            spam_score++;
        }
    }
    
    // Check for spam characters
    for (int i = 0; i < MAX_MESSAGE_LENGTH; i++) {
        if (isalnum(message[i]) == 0) {
            spam_score++;
        }
    }
    
    // Check for spam email address
    char *email_regex = "^[_a-z0-9-]+(\\.[_a-z0-9-]+)*@[a-z0-9-]+(\\.[a-z0-9-]+)*(\\.[a-z]{2,4})$";
    if (strstr(email, email_regex) == NULL) {
        spam_score++;
    }
    
    if (spam_score > 0) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }
    
    return 0;
}