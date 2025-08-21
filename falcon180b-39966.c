//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 1000

typedef struct {
    char name[50];
    char address[100];
    char phone[15];
    char email[50];
    char education[100];
    char experience[200];
} Resume;

Resume parseResume(char *input) {
    Resume resume;
    char *token = strtok(input, ",");
    int i = 0;

    while (token!= NULL) {
        if (i == 0) {
            strcpy(resume.name, token);
        } else if (i == 1) {
            strcpy(resume.address, token);
        } else if (i == 2) {
            strcpy(resume.phone, token);
        } else if (i == 3) {
            strcpy(resume.email, token);
        } else if (i == 4) {
            strcpy(resume.education, token);
        } else if (i == 5) {
            strcpy(resume.experience, token);
        }

        i++;
        token = strtok(NULL, ",");
    }

    return resume;
}

int main() {
    char input[MAX_RESUME_LENGTH];
    Resume resume;

    printf("Enter resume in the following format: Name,Address,Phone,Email,Education,Experience\n");
    fgets(input, MAX_RESUME_LENGTH, stdin);

    resume = parseResume(input);

    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Phone: %s\n", resume.phone);
    printf("Email: %s\n", resume.email);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);

    return 0;
}