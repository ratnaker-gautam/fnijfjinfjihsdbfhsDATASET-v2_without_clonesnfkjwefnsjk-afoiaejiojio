//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_SIZE 100
#define MAX_EMAIL_SIZE 100
#define MAX_SUBJECT_SIZE 200
#define MAX_BODY_SIZE 1000
#define MAX_RECIPIENTS 1000

typedef struct recipient {
    char name[MAX_NAME_SIZE];
    char email[MAX_EMAIL_SIZE];
} Recipient;

typedef struct message {
    char subject[MAX_SUBJECT_SIZE];
    char body[MAX_BODY_SIZE];
    Recipient recipients[MAX_RECIPIENTS];
    int num_recipients;
} Message;

void add_recipient(Message* msg) {
    printf("Enter recipient name: ");
    scanf("%s", msg->recipients[msg->num_recipients].name);
    printf("Enter recipient email: ");
    scanf("%s", msg->recipients[msg->num_recipients].email);
    msg->num_recipients++;
}

void send_message(Message* msg) {
    printf("Sending message to %d recipients:\n", msg->num_recipients);
    for (int i = 0; i < msg->num_recipients; i++) {
        printf("Name: %s\nEmail: %s\n", msg->recipients[i].name, msg->recipients[i].email);
    }
}

int main() {
    Message msg;
    msg.num_recipients = 0;

    printf("Enter message subject: ");
    scanf("%s", msg.subject);

    printf("Enter message body: ");
    fgets(msg.body, MAX_BODY_SIZE, stdin);

    while (1) {
        printf("Do you want to add a recipient? (y/n): ");
        char choice;
        scanf(" %c", &choice);
        if (choice == 'y' || choice == 'Y') {
            add_recipient(&msg);
        } else if (choice == 'n' || choice == 'N') {
            break;
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }

    send_message(&msg);

    return 0;
}