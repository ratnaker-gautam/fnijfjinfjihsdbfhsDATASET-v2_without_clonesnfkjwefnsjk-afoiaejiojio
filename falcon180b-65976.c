//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 1000
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

contact mailing_list[MAX_LIST_SIZE];
int num_contacts = 0;

void add_contact(char *name, char *email) {
    if (num_contacts >= MAX_LIST_SIZE) {
        printf("Error: Mailing list is full.\n");
        return;
    }
    strcpy(mailing_list[num_contacts].name, name);
    strcpy(mailing_list[num_contacts].email, email);
    num_contacts++;
}

void remove_contact(char *email) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(mailing_list[i].email, email) == 0) {
            num_contacts--;
            memmove(&mailing_list[i], &mailing_list[i+1], (num_contacts - i) * sizeof(contact));
            break;
        }
    }
}

void print_contacts() {
    int i;
    for (i = 0; i < num_contacts; i++) {
        printf("Name: %s\nEmail: %s\n", mailing_list[i].name, mailing_list[i].email);
    }
}

void send_email(char *subject, char *message, char *recipient) {
    printf("Sending email to %s...\n", recipient);
    printf("Subject: %s\n", subject);
    printf("Message:\n%s", message);
}

int main() {
    add_contact("John Doe", "john.doe@example.com");
    add_contact("Jane Smith", "jane.smith@example.com");
    print_contacts();
    remove_contact("john.doe@example.com");
    print_contacts();
    send_email("Test Email", "Hello, World!", "jane.smith@example.com");
    return 0;
}