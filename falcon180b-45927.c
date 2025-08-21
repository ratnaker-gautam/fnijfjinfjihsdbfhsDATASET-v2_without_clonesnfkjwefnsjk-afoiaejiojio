//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SUBJECT_LENGTH 200
#define MAX_MESSAGE_LENGTH 1000
#define MAX_RECIPIENTS 1000

typedef struct recipient {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Recipient;

typedef struct message {
    char subject[MAX_SUBJECT_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} Message;

void add_recipient(Recipient *recipients, int *num_recipients, char *name, char *email) {
    strncpy(recipients[*num_recipients].name, name, MAX_NAME_LENGTH);
    strncpy(recipients[*num_recipients].email, email, MAX_EMAIL_LENGTH);
    (*num_recipients)++;
}

void send_message(Recipient *recipients, int num_recipients, Message *message) {
    time_t now = time(NULL);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));

    printf("Sending message to %d recipients...\n", num_recipients);
    for (int i = 0; i < num_recipients; i++) {
        printf("Sending message to %s <%s>...\n", recipients[i].name, recipients[i].email);
    }
    printf("Message sent successfully!\n");
}

int main() {
    Recipient recipients[MAX_RECIPIENTS];
    int num_recipients = 0;

    add_recipient(recipients, &num_recipients, "John Doe", "john.doe@example.com");
    add_recipient(recipients, &num_recipients, "Jane Doe", "jane.doe@example.com");

    Message message;
    strncpy(message.subject, "Test Message", MAX_SUBJECT_LENGTH);
    strncpy(message.message, "Hello World!", MAX_MESSAGE_LENGTH);

    send_message(recipients, num_recipients, &message);

    return 0;
}