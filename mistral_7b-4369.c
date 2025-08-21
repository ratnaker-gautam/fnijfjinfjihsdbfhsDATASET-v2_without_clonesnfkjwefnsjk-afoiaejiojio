//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_PHONE_LEN 20
#define MAX_EMAIL_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
    char email[MAX_EMAIL_LEN];
} Contact;

Contact parse_contact(char *line) {
    Contact contact;
    char *token;
    int field = 0;

    memset(&contact, '\0', sizeof(Contact));

    token = strtok(line, "|");

    if (token != NULL) {
        strcpy(contact.name, token);
        field++;
    }

    token = strtok(NULL, "|");

    if (token != NULL) {
        int i = 0;
        for (; i < MAX_PHONE_LEN && token[i] != '\0'; i++) {
            contact.phone[i] = token[i];
        }
        contact.phone[i] = '\0';
        field++;
    }

    token = strtok(NULL, "|");

    if (token != NULL) {
        int i = 0;
        for (; i < MAX_EMAIL_LEN && token[i] != '\0'; i++) {
            contact.email[i] = token[i];
        }
        contact.email[i] = '\0';
        field++;
    }

    if (field != 3) {
        printf("Invalid contact format: %s\n", line);
        contact.name[0] = '\0';
    }

    return contact;
}

int main() {
    FILE *fp;
    char line[1024];
    Contact contact;

    fp = fopen("contacts.txt", "r");

    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        contact = parse_contact(line);

        if (strlen(contact.name) > 0) {
            printf("Name: %s\n", contact.name);
            printf("Phone: %s\n", contact.phone);
            printf("Email: %s\n", contact.email);
            printf("\n");
        }
    }

    fclose(fp);

    return 0;
}

// File: contacts.txt
// John Doe|123-456-7890|john.doe@example.com
// Jane Smith|555-555-5555|jane.smith@example.com
// ...