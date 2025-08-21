//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECIPIENTS 1000
#define MAX_RECIPIENT_NAME_LENGTH 100
#define MAX_RECIPIENT_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_RECIPIENT_NAME_LENGTH];
    char email[MAX_RECIPIENT_EMAIL_LENGTH];
} recipient;

void add_recipient(recipient* recipients, int num_recipients, char* name, char* email) {
    if(num_recipients >= MAX_RECIPIENTS) {
        printf("Error: Maximum number of recipients reached.\n");
        return;
    }

    strncpy(recipients[num_recipients].name, name, MAX_RECIPIENT_NAME_LENGTH - 1);
    strncpy(recipients[num_recipients].email, email, MAX_RECIPIENT_EMAIL_LENGTH - 1);

    num_recipients++;
}

void remove_recipient(recipient* recipients, int num_recipients, char* email) {
    int i;

    for(i = 0; i < num_recipients; i++) {
        if(strcmp(recipients[i].email, email) == 0) {
            num_recipients--;

            if(i < num_recipients) {
                memmove(&recipients[i], &recipients[i + 1], sizeof(recipient) * (num_recipients - i));
            }

            break;
        }
    }
}

void send_email(recipient* recipients, int num_recipients, char* subject, char* body) {
    printf("Sending email to %d recipients...\n", num_recipients);
}

int main() {
    recipient recipients[MAX_RECIPIENTS];
    int num_recipients = 0;

    add_recipient(recipients, num_recipients, "John Doe", "johndoe@example.com");
    add_recipient(recipients, num_recipients, "Jane Doe", "janedoe@example.com");

    send_email(recipients, num_recipients, "Test Email", "This is a test email. ");

    remove_recipient(recipients, num_recipients, "johndoe@example.com");

    send_email(recipients, num_recipients, "Another Test Email", "This is another test email. ");

    return 0;
}