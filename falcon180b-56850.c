//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_PHONE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    char phone[MAX_PHONE_LEN];
} contact;

void read_resume(FILE* fp, contact* resume) {
    char line[MAX_NAME_LEN];
    char* token;
    int name_found = 0;
    int email_found = 0;
    int phone_found = 0;

    while (fgets(line, MAX_NAME_LEN, fp)!= NULL) {
        token = strtok(line, "\n");
        if (token == NULL) {
            continue;
        }
        if (name_found == 0 && strcmp(token, "Name:") == 0) {
            strcpy(resume->name, strtok(NULL, "\n"));
            name_found = 1;
        } else if (email_found == 0 && strcmp(token, "Email:") == 0) {
            strcpy(resume->email, strtok(NULL, "\n"));
            email_found = 1;
        } else if (phone_found == 0 && strcmp(token, "Phone:") == 0) {
            strcpy(resume->phone, strtok(NULL, "\n"));
            phone_found = 1;
        }
    }
}

int main() {
    FILE* fp;
    contact resume;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening resume file.\n");
        exit(1);
    }

    read_resume(fp, &resume);

    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);

    fclose(fp);
    return 0;
}