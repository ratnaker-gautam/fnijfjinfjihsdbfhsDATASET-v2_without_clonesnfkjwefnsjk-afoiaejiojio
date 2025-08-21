//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define EMAIL_SIZE 1024
#define NAME_SIZE 100
#define SUBJECT_SIZE 256
#define MESSAGE_SIZE 2048
#define RECIPIENTS_SIZE 512

typedef struct {
    char name[NAME_SIZE];
    char email[EMAIL_SIZE];
} User;

typedef struct {
    char subject[SUBJECT_SIZE];
    char message[MESSAGE_SIZE];
    char recipients[RECIPIENTS_SIZE];
    time_t timestamp;
} Email;

void compose_email(User sender, Email *email) {
    printf("\nMy Dear %s,\n", sender.name);
    printf("Oh! The pen quivers as my heart dances with joy! Let's compose a love letter.\n");
    
    printf("To whom shall I send my whispers of affection? (Enter email addresses, separated by commas): ");
    fgets(email->recipients, RECIPIENTS_SIZE, stdin);
    email->recipients[strcspn(email->recipients, "\n")] = 0; // Remove trailing newline

    printf("What sweet subject should we adorn this love letter with? ");
    fgets(email->subject, SUBJECT_SIZE, stdin);
    email->subject[strcspn(email->subject, "\n")] = 0; // Remove trailing newline

    printf("And what heartfelt message shall I pour from my soul?\n");
    printf("(You may write as long as you desire)\n");
    printf("Message: ");
    fgets(email->message, MESSAGE_SIZE, stdin);
    email->message[strcspn(email->message, "\n")] = 0; // Remove trailing newline

    email->timestamp = time(NULL);
    printf("\nAh, the letter grows fonder in the night of the moonlit sky.\n");
}

void send_email(User sender, Email email) {
    printf("\nSending your sweet nothings...\n");
    
    char dateBuffer[100];
    strftime(dateBuffer, sizeof(dateBuffer), "%Y-%m-%d %H:%M:%S", localtime(&email.timestamp));
    
    printf("From: %s <%s>\n", sender.name, sender.email);
    printf("To: %s\n", email.recipients);
    printf("Subject: %s\n", email.subject);
    printf("Date: %s\n", dateBuffer);
    printf("Message:\n%s\n", email.message);

    printf("\nDevotion have carried your delicate scent across the ether!\n");
}

int main() {
    User sender;

    printf("Welcome, my love! Please share your name: ");
    fgets(sender.name, NAME_SIZE, stdin);
    sender.name[strcspn(sender.name, "\n")] = 0; // Remove trailing newline

    printf("And your darling email address: ");
    fgets(sender.email, EMAIL_SIZE, stdin);
    sender.email[strcspn(sender.email, "\n")] = 0; // Remove trailing newline

    Email email;

    compose_email(sender, &email);
    send_email(sender, email);

    printf("\nAs you drift into sweet dreams, know that your words are carried like whispers on the wind.\n");
    printf("Until next time, farewell, my heart awaits our next rendezvous...\n");
    
    return 0;
}