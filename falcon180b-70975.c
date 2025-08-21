//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: complex
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_STR_LEN 100
#define MAX_RECIPIENTS 100
#define DELIMITER ","

typedef struct {
    char name[MAX_STR_LEN];
    char email[MAX_STR_LEN];
} recipient;

typedef struct {
    char subject[MAX_STR_LEN];
    char message[MAX_STR_LEN];
    recipient recipients[MAX_RECIPIENTS];
    int num_recipients;
} message;

void read_recipients(recipient *recipients, int *num_recipients, char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char line[MAX_STR_LEN];
    int i = 0;
    while (fgets(line, MAX_STR_LEN, f)!= NULL) {
        char *token = strtok(line, DELIMITER);
        strcpy(recipients[i].name, token);
        token = strtok(NULL, DELIMITER);
        strcpy(recipients[i].email, token);
        i++;
    }
    *num_recipients = i;

    fclose(f);
}

void send_message(message *msg) {
    printf("Subject: %s\n", msg->subject);
    printf("Message:\n%s", msg->message);

    for (int i = 0; i < msg->num_recipients; i++) {
        printf("Recipient %d:\nName: %s\nEmail: %s\n", i+1, msg->recipients[i].name, msg->recipients[i].email);
    }
}

int main() {
    message msg;
    recipient recipients[MAX_RECIPIENTS];
    int num_recipients = 0;

    strcpy(msg.subject, "Test Message");
    strcpy(msg.message, "This is a test message to demonstrate the mailing list manager program.");

    read_recipients(recipients, &num_recipients, "recipients.txt");

    msg.num_recipients = num_recipients;
    for (int i = 0; i < num_recipients; i++) {
        strcpy(msg.recipients[i].name, recipients[i].name);
        strcpy(msg.recipients[i].email, recipients[i].email);
    }

    send_message(&msg);

    return 0;
}