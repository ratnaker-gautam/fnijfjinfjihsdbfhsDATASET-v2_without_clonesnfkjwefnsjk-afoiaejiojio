//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_NAME_LEN 256
#define MAX_ADDR_LEN 256
#define MAX_PHONE_LEN 64
#define MAX_EMAIL_LEN 256

typedef struct {
    char name[MAX_NAME_LEN];
    char address[MAX_ADDR_LEN];
    char phone[MAX_PHONE_LEN];
    char email[MAX_EMAIL_LEN];
} Contact;

int main() {
    FILE* fp;
    char line[MAX_LINE_LEN];
    char* token;
    Contact contact;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        token = strtok(line, ",");
        if (token == NULL)
            continue;
        strcpy(contact.name, token);

        token = strtok(NULL, ",");
        if (token == NULL)
            continue;
        strcpy(contact.address, token);

        token = strtok(NULL, ",");
        if (token == NULL)
            continue;
        strcpy(contact.phone, token);

        token = strtok(NULL, ",");
        if (token == NULL)
            continue;
        strcpy(contact.email, token);

        printf("Name: %s\n", contact.name);
        printf("Address: %s\n", contact.address);
        printf("Phone: %s\n", contact.phone);
        printf("Email: %s\n\n", contact.email);
    }

    fclose(fp);

    return 0;
}