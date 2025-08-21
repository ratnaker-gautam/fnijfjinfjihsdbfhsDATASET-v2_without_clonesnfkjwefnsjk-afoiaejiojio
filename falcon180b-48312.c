//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_ADDRESS_LEN 100
#define MAX_SUBJECT_LEN 100
#define MAX_MESSAGE_LEN 1000
#define MAX_RECIPIENTS 100

typedef struct {
    char name[MAX_NAME_LEN];
    char address[MAX_ADDRESS_LEN];
} Recipient;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char message[MAX_MESSAGE_LEN];
    int num_recipients;
    Recipient recipients[MAX_RECIPIENTS];
} Message;

void add_recipient(Message* msg, char* name, char* address) {
    Recipient* recipient = &msg->recipients[msg->num_recipients];
    strncpy(recipient->name, name, MAX_NAME_LEN);
    strncpy(recipient->address, address, MAX_ADDRESS_LEN);
    msg->num_recipients++;
}

void send_message(Message* msg) {
    FILE* fp;
    char filename[100];
    sprintf(filename, "message_%d.txt", msg->num_recipients);
    fp = fopen(filename, "w");
    fprintf(fp, "To: %s\n", msg->recipients[0].address);
    fprintf(fp, "From: sender@example.com\n");
    fprintf(fp, "Subject: %s\n", msg->subject);
    fprintf(fp, "\n%s", msg->message);
    fclose(fp);
    system("cat message_1.txt | sendmail recipient1@example.com");
}

int main() {
    Message msg;
    strcpy(msg.subject, "Test Message");
    strcpy(msg.message, "Hello, World!");
    add_recipient(&msg, "John Doe", "johndoe@example.com");
    add_recipient(&msg, "Jane Doe", "janedoe@example.com");
    send_message(&msg);
    return 0;
}