//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: modular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_NUMBER_LENGTH 15

struct contact {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
};

struct contact* parse_resume(char* resume) {
    struct contact* contacts = (struct contact*) malloc(sizeof(struct contact));
    char* token = strtok(resume, " \t");
    while (token!= NULL) {
        if (strncmp(token, "Name:", 5) == 0) {
            token += 5;
            token = strtok(NULL, ":");
            token = strtok(NULL, "\n");
            if (token!= NULL) {
                strncpy(contacts->name, token, MAX_NAME_LENGTH);
            }
        } else if (strncmp(token, "Email:", 6) == 0) {
            token += 6;
            token = strtok(NULL, ":");
            token = strtok(NULL, "\n");
            if (token!= NULL) {
                strncpy(contacts->email, token, MAX_EMAIL_LENGTH);
            }
        } else if (strncmp(token, "Phone:", 5) == 0) {
            token += 5;
            token = strtok(NULL, ":");
            token = strtok(NULL, "\n");
            if (token!= NULL) {
                strncpy(contacts->phone_number, token, MAX_PHONE_NUMBER_LENGTH);
            }
        } else {
            // ignore other tokens
        }
        token = strtok(NULL, " \t");
    }
    return contacts;
}

int main() {
    char resume[1000];
    printf("Enter a resume:\n");
    scanf("%[^\n]%*c", resume);
    struct contact* contacts = parse_resume(resume);
    if (contacts!= NULL) {
        printf("Name: %s\n", contacts->name);
        printf("Email: %s\n", contacts->email);
        printf("Phone number: %s\n", contacts->phone_number);
        free(contacts);
    } else {
        printf("No contacts found.\n");
    }
    return 0;
}