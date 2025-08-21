//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char name[MAX_LEN];
    char email[MAX_LEN];
    char phone[MAX_LEN];
} Resume;

Resume parseResume(char* resume) {
    Resume res;
    char* token;
    char* name_end;
    char* email_end;
    char* phone_end;
    strcpy(res.name, resume);
    token = strtok(res.name, ",");
    while (token!= NULL) {
        if (strcmp(token, "Name") == 0) {
            name_end = strchr(token, '"');
            if (name_end!= NULL) {
                *name_end = '\0';
            }
        }
        if (strcmp(token, "Email") == 0) {
            email_end = strchr(token, '"');
            if (email_end!= NULL) {
                *email_end = '\0';
            }
        }
        if (strcmp(token, "Phone") == 0) {
            phone_end = strchr(token, '"');
            if (phone_end!= NULL) {
                *phone_end = '\0';
            }
        }
        token = strtok(NULL, ",");
    }
    strcpy(res.email, resume + strlen(res.name));
    strcpy(res.phone, resume + strlen(res.name) + strlen(res.email));
    return res;
}

int main() {
    char resume[] = "John, Doe, john@example.com, 123-456-7890";
    Resume parsed_resume = parseResume(resume);
    printf("Name: %s\n", parsed_resume.name);
    printf("Email: %s\n", parsed_resume.email);
    printf("Phone: %s\n", parsed_resume.phone);
    return 0;
}