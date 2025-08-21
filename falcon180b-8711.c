//Falcon-180B DATASET v1.0 Category: Email Client ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EMAILS 1000
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 10000
#define MAX_ATTACHMENTS 10
#define MAX_ATTACHMENT_SIZE 1000000

typedef struct {
    char from[MAX_EMAILS];
    char to[MAX_EMAILS];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
    int num_attachments;
    char attachments[MAX_ATTACHMENTS][MAX_ATTACHMENT_SIZE];
} email;

void send_email(email* msg) {
    printf("Sending email:\n");
    printf("From: %s\n", msg->from);
    printf("To: %s\n", msg->to);
    printf("Subject: %s\n", msg->subject);
    printf("Body:\n%s\n", msg->body);
    for (int i = 0; i < msg->num_attachments; i++) {
        printf("Attachment %d:\n", i+1);
        printf("%s\n", msg->attachments[i]);
    }
}

int main() {
    email msg;
    memset(&msg, 0, sizeof(msg));

    printf("Enter your name: ");
    scanf("%s", msg.from);

    printf("Enter recipient's name: ");
    scanf("%s", msg.to);

    printf("Enter subject: ");
    scanf("%s", msg.subject);

    printf("Enter body:\n");
    fgets(msg.body, MAX_BODY_LENGTH, stdin);
    msg.body[strcspn(msg.body, "\n")] = '\0';

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Send email\n");
        printf("2. Add attachment\n");
        printf("3. Save email as draft\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                send_email(&msg);
                break;
            case 2:
                printf("Enter attachment filename: ");
                scanf("%s", msg.attachments[msg.num_attachments]);
                msg.num_attachments++;
                break;
            case 3:
                printf("Email saved as draft.\n");
                break;
            case 4:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}