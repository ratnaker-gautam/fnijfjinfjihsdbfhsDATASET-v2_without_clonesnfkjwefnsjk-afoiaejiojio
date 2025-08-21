//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_PHONE_LEN 20
#define MAX_ADDRESS_LEN 200

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    char phone[MAX_PHONE_LEN];
    char address[MAX_ADDRESS_LEN];
} Contact;

void parseResume(char* resumeText, Contact* contact) {
    char* currentSection = NULL;
    char* line = strtok(resumeText, "\n");

    while (line!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            currentSection = "name";
        } else if (strstr(line, "Email:")!= NULL) {
            currentSection = "email";
        } else if (strstr(line, "Phone:")!= NULL) {
            currentSection = "phone";
        } else if (strstr(line, "Address:")!= NULL) {
            currentSection = "address";
        }

        if (currentSection!= NULL) {
            strcat(contact->name, line);
            strcat(contact->name, " ");
        }

        line = strtok(NULL, "\n");
    }
}

int main() {
    FILE* fp = fopen("resume.txt", "r");
    char resumeText[1000];

    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    fread(resumeText, sizeof(char), 1000, fp);
    fclose(fp);

    Contact contact;
    memset(&contact, 0, sizeof(Contact));

    parseResume(resumeText, &contact);

    printf("Name: %s\n", contact.name);
    printf("Email: %s\n", contact.email);
    printf("Phone: %s\n", contact.phone);
    printf("Address: %s\n", contact.address);

    return 0;
}