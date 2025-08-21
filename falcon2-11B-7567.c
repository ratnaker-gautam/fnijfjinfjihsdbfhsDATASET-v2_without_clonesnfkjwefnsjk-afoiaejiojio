//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_PHONE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    char phone[MAX_PHONE_LEN];
} Resume;

int main(int argc, char *argv[]) {
    Resume resume;
    char input[1000];
    char *email_pattern = "([\\w\\.-]+)@([\\w\\.-]+)";
    char *phone_pattern = "(\\d{3}-)?\\d{3}-\\d{4}";
    char *name_pattern = "[A-Z][a-z]+\\s[A-Z][a-z]+\\s[A-Z][a-z]+";

    if (argc!= 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(input, sizeof(input), fp)!= NULL) {
        if (regexec(&email_pattern, input, 0, NULL, 0) == 0) {
            resume.email[strlen(resume.email)] = '\0';
            sscanf(input, email_pattern, resume.email);
        }
        if (regexec(&phone_pattern, input, 0, NULL, 0) == 0) {
            resume.phone[strlen(resume.phone)] = '\0';
            sscanf(input, phone_pattern, resume.phone);
        }
        if (regexec(&name_pattern, input, 0, NULL, 0) == 0) {
            resume.name[strlen(resume.name)] = '\0';
            sscanf(input, name_pattern, resume.name);
        }
    }

    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);

    fclose(fp);
    return 0;
}