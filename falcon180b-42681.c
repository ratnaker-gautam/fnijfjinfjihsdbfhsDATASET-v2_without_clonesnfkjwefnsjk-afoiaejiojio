//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 100
#define MAX_SUBJECT_LENGTH 80
#define MAX_MESSAGE_LENGTH 1024

typedef struct {
    char name[MAX_SUBJECT_LENGTH];
    char email[MAX_SUBJECT_LENGTH];
} subscriber;

subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void add_subscriber(char* name, char* email) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);

    num_subscribers++;
}

void send_message(char* subject, char* message) {
    FILE* fp;
    int i;

    fp = fopen("message.txt", "w");
    if (fp == NULL) {
        printf("Error: Could not create message file.\n");
        return;
    }

    fprintf(fp, "Subject: %s\n", subject);
    fprintf(fp, "\n");
    fprintf(fp, "%s", message);

    fclose(fp);

    system("mail -s \"Mailing List Message\" subscriber1@example.com < message.txt");
    system("mail -s \"Mailing List Message\" subscriber2@example.com < message.txt");
    system("mail -s \"Mailing List Message\" subscriber3@example.com < message.txt");
}

int main() {
    add_subscriber("John Doe", "john.doe@example.com");
    add_subscriber("Jane Doe", "jane.doe@example.com");

    send_message("Test Message", "This is a test message from the mailing list.");

    return 0;
}