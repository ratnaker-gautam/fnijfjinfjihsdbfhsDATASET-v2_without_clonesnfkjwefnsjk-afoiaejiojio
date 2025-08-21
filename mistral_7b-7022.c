//MISTRAL-7B DATASET v1.0 Category: Phone Book ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50
#define PHONE_LENGTH 20
#define EMAIL_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    char phone[PHONE_LENGTH];
    char email[EMAIL_LENGTH];
} Contact;

void generate_random_contact(Contact *contact) {
    int i;
    char name[NAME_LENGTH], temp[PHONE_LENGTH], email[EMAIL_LENGTH];

    for (i = 0; i < NAME_LENGTH; i++) {
        name[i] = 'A' + rand() % 26;
        if (i == 0) {
            name[i] = (rand() % 2) ? toupper(name[i]) : name[i];
        }
    }
    name[NAME_LENGTH - 1] = '\0';

    for (i = 0; i < PHONE_LENGTH; i++) {
        temp[i] = '0' + rand() % 10;
        if (i == 0) {
            temp[i] = '(';
        } else if (i < PHONE_LENGTH - 10) {
            temp[i] = '0' + rand() % 10;
        } else if (i == PHONE_LENGTH - 10) {
            temp[i] = ')';
        } else if (i < PHONE_LENGTH - 3) {
            temp[i] = '-';
        } else {
            temp[i] = '0' + rand() % 10;
        }
    }
    temp[PHONE_LENGTH] = '\0';

    for (i = 0; i < EMAIL_LENGTH; i++) {
        email[i] = 'a' + rand() % 26;
        if (i == 0 || i == EMAIL_LENGTH - 1) {
            email[i] = '.' || email[i] == '@';
        }
    }
    email[EMAIL_LENGTH - 1] = '\0';

    strcpy(contact->name, name);
    strcpy(contact->phone, temp);
    strcpy(contact->email, email);
}

int main() {
    srand(time(NULL));
    Contact contacts[MAX_ENTRIES];

    for (int i = 0; i < MAX_ENTRIES; i++) {
        generate_random_contact(&contacts[i]);
        printf("Entry %d:\nName: %s\nPhone: %s\nEmail: %s\n", i + 1, contacts[i].name, contacts[i].phone, contacts[i].email);
    }

    return 0;
}