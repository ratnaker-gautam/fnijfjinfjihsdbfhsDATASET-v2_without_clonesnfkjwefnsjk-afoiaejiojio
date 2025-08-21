//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 64
#define MAX_EMAIL_LEN 128
#define MAX_SUBJECTS 64
#define MAX_BODY_LEN 2048
#define MAX_RECIPIENTS 100

typedef struct recipient {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Recipient;

typedef struct message {
    char subject[MAX_SUBJECTS];
    char body[MAX_BODY_LEN];
    int num_recipients;
    Recipient recipients[MAX_RECIPIENTS];
} Message;

int main(int argc, char *argv[]) {
    Message message;
    int i, j, num_recipients = 0;
    char input[MAX_BODY_LEN];

    // Read message from standard input
    printf("Enter message subject: ");
    fgets(message.subject, MAX_SUBJECTS, stdin);
    message.subject[strcspn(message.subject, "\n")] = '\0';

    printf("Enter message body: ");
    fgets(input, MAX_BODY_LEN, stdin);
    message.body[0] = '\0';
    strncat(message.body, input, MAX_BODY_LEN - 1);

    // Parse recipients from message body
    char *token = strtok(message.body, ",");
    while (token!= NULL) {
        Recipient recipient;
        strcpy(recipient.name, "");
        strcpy(recipient.email, "");

        char *name_token = strtok(token, " ");
        if (name_token!= NULL) {
            strncpy(recipient.name, name_token, MAX_NAME_LEN - 1);
        }

        char *email_token = strtok(NULL, " ");
        if (email_token!= NULL) {
            strncpy(recipient.email, email_token, MAX_EMAIL_LEN - 1);
        }

        if (strlen(recipient.name) > 0 && strlen(recipient.email) > 0) {
            message.recipients[num_recipients++] = recipient;
        }

        token = strtok(NULL, ",");
    }
    message.num_recipients = num_recipients;

    // Send message to recipients
    for (i = 0; i < num_recipients; i++) {
        Recipient recipient = message.recipients[i];
        printf("Sending message to %s <%s>\n", recipient.name, recipient.email);
    }

    return 0;
}