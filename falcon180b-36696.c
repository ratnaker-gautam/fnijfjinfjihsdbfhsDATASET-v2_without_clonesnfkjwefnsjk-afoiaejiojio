//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_SUBJECTS 100
#define MAX_MESSAGES 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} contact;

typedef struct {
    char subject[MAX_SUBJECTS];
    char message[MAX_MESSAGES];
    contact *recipient;
} message;

int main() {
    FILE *fp;
    char ch;
    int count = 0;
    contact contacts[100];
    message messages[100];

    // Load contacts from file
    fp = fopen("contacts.txt", "r");
    if (fp == NULL) {
        printf("Error loading contacts.\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (count >= 100) {
            printf("Maximum number of contacts reached.\n");
            break;
        }

        contacts[count].name[0] = '\0';
        contacts[count].email[0] = '\0';

        while (isspace(ch)) {
            ch = fgetc(fp);
        }

        if (ch == '\n') {
            count++;
            continue;
        }

        if (isspace(ch)) {
            strcat(contacts[count].name, " ");
        } else {
            strcat(contacts[count].name, &ch);
        }

        while (!isspace(ch) && ch!= '@') {
            ch = fgetc(fp);
        }

        if (ch!= '@') {
            printf("Invalid email address: %s\n", contacts[count].name);
            exit(1);
        }

        contacts[count].email[0] = '\0';

        while (!isspace(ch) && ch!= '\n') {
            strcat(contacts[count].email, &ch);
            ch = fgetc(fp);
        }

        count++;
    }

    fclose(fp);

    // Send message to contacts
    printf("Enter subject: ");
    fgets(messages[0].subject, MAX_SUBJECTS, stdin);

    printf("Enter message: ");
    fgets(messages[0].message, MAX_MESSAGES, stdin);

    messages[0].recipient = &contacts[0];

    for (int i = 1; i < count; i++) {
        strcpy(messages[i].subject, messages[0].subject);
        strcpy(messages[i].message, messages[0].message);
        messages[i].recipient = &contacts[i];
    }

    for (int i = 0; i < count; i++) {
        printf("Sending message to %s...\n", contacts[i].name);
        system("mail -s \"Subject\" \"recipient@example.com\" < message.txt");
    }

    return 0;
}