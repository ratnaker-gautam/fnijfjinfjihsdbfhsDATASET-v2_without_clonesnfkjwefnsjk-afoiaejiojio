//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

typedef struct {
    char name[MAX_WORD_LEN];
    char address[MAX_WORD_LEN];
    char phone[MAX_WORD_LEN];
    char email[MAX_WORD_LEN];
} Contact;

int main() {
    FILE *fp;
    char line[MAX_WORDS * MAX_WORD_LEN];
    char *token;
    Contact contact;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        if (token!= NULL) {
            strcpy(contact.name, token);
        }

        token = strtok(NULL, " ");
        if (token!= NULL) {
            strcpy(contact.address, token);
        }

        token = strtok(NULL, " ");
        if (token!= NULL) {
            strcpy(contact.phone, token);
        }

        token = strtok(NULL, " ");
        if (token!= NULL) {
            strcpy(contact.email, token);
        }

        printf("Name: %s\n", contact.name);
        printf("Address: %s\n", contact.address);
        printf("Phone: %s\n", contact.phone);
        printf("Email: %s\n\n", contact.email);
    }

    fclose(fp);
    return 0;
}