//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100

struct person {
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
};

struct person parse_resume(char *resume) {
    struct person person = {0};
    char *name_start, *email_start, *phone_start;

    name_start = strstr(resume, "Name:");
    if (name_start!= NULL) {
        name_start += strlen("Name:");
        strncpy(person.name, name_start, MAX_NAME_LENGTH - 1);
        person.name[MAX_NAME_LENGTH - 1] = '\0';
    }

    email_start = strstr(resume, "Email:");
    if (email_start!= NULL) {
        email_start += strlen("Email:");
        strncpy(person.email, email_start, MAX_NAME_LENGTH - 1);
        person.email[MAX_NAME_LENGTH - 1] = '\0';
    }

    phone_start = strstr(resume, "Phone:");
    if (phone_start!= NULL) {
        phone_start += strlen("Phone:");
        strncpy(person.phone, phone_start, MAX_NAME_LENGTH - 1);
        person.phone[MAX_NAME_LENGTH - 1] = '\0';
    }

    return person;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char resume[100000];
    fread(resume, sizeof(char), sizeof(resume), fp);
    fclose(fp);

    struct person person = parse_resume(resume);

    printf("Name: %s\n", person.name);
    printf("Email: %s\n", person.email);
    printf("Phone: %s\n", person.phone);

    return 0;
}