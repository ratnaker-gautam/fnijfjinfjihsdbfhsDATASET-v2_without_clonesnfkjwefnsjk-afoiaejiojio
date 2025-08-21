//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000
#define MAX_SPAM_WORDS 50
#define MAX_SPAM_WORD_LENGTH 30

typedef struct {
    char sender[50];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} Email;

typedef struct {
    char words[MAX_SPAM_WORDS][MAX_SPAM_WORD_LENGTH];
    int count;
} SpamWords;

void initializeSpamWords(SpamWords *spamWords) {
    // Add some common spam words
    strcpy(spamWords->words[0], "money");
    strcpy(spamWords->words[1], "win");
    strcpy(spamWords->words[2], "free");
    strcpy(spamWords->words[3], "cash");
    strcpy(spamWords->words[4], "prize");
    strcpy(spamWords->words[5], "click");
    strcpy(spamWords->words[6], "offer");
    strcpy(spamWords->words[7], "limited");
    strcpy(spamWords->words[8], "urgent");
    strcpy(spamWords->words[9], "reward");
    
    spamWords->count = 10; // Total number of spam words initialized
}

int containsSpamWord(const char *text, SpamWords *spamWords) {
    for (int i = 0; i < spamWords->count; i++) {
        if (strstr(text, spamWords->words[i]) != NULL) {
            return 1; // Found a spam word
        }
    }
    return 0; // No spam words found
}

void checkEmail(Email *email, SpamWords *spamWords) {
    int spamCount = 0;

    if (containsSpamWord(email->subject, spamWords)) {
        printf("Spam detected in Subject: '%s'\n", email->subject);
        spamCount++;
    }

    if (containsSpamWord(email->body, spamWords)) {
        printf("Spam detected in Body: '%s'\n", email->body);
        spamCount++;
    }

    if (spamCount == 0) {
        printf("No spam detected in Email from: '%s'\n", email->sender);
    }
}

void inputEmail(Email *email) {
    printf("Enter sender's email: ");
    fgets(email->sender, sizeof(email->sender), stdin);
    email->sender[strcspn(email->sender, "\n")] = 0; // Remove newline

    printf("Enter subject: ");
    fgets(email->subject, sizeof(email->subject), stdin);
    email->subject[strcspn(email->subject, "\n")] = 0;

    printf("Enter email body (end with a '.' on a new line):\n");
    char buffer[MAX_BODY_LENGTH];
    strcpy(email->body, "");
    
    while (1) {
        fgets(buffer, sizeof(buffer), stdin);
        if (strcmp(buffer, ".\n") == 0) {
            break;
        }
        strncat(email->body, buffer, sizeof(email->body) - strlen(email->body) - 1);
    }
}

int main() {
    Email emails[MAX_EMAILS];
    SpamWords spamWords;
    initializeSpamWords(&spamWords);

    int emailCount = 0;

    while (emailCount < MAX_EMAILS) {
        printf("\nEnter details for Email %d:\n", emailCount + 1);
        inputEmail(&emails[emailCount]);
        checkEmail(&emails[emailCount], &spamWords);
        
        emailCount++;
        char moreEmails[3];
        printf("Do you want to enter another email? (yes/no): ");
        fgets(moreEmails, sizeof(moreEmails), stdin);
        moreEmails[strcspn(moreEmails, "\n")] = 0; // Remove newline
        
        if (strcasecmp(moreEmails, "no") == 0) {
            break;
        }
    }

    printf("\n--- Email analysis complete! ---\n");
    return 0;
}