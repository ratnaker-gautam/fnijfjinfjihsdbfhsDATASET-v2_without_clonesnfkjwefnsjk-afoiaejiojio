//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_SIZE 100

struct Resume {
    char name[MAX_LINE_SIZE];
    char email[MAX_LINE_SIZE];
    char phone[MAX_LINE_SIZE];
    char address[MAX_LINE_SIZE];
    char education[MAX_LINE_SIZE];
    char experience[MAX_LINE_SIZE];
};

int parseResume(char *line, struct Resume *resume) {
    char *token;
    int i = 0;

    // Name
    token = strtok(line, ",");
    if (token == NULL) {
        return -1;
    }
    strcpy(resume->name, token);

    // Email
    token = strtok(NULL, ",");
    if (token == NULL) {
        return -1;
    }
    strcpy(resume->email, token);

    // Phone
    token = strtok(NULL, ",");
    if (token == NULL) {
        return -1;
    }
    strcpy(resume->phone, token);

    // Address
    token = strtok(NULL, ",");
    if (token == NULL) {
        return -1;
    }
    strcpy(resume->address, token);

    // Education
    token = strtok(NULL, ",");
    if (token == NULL) {
        return -1;
    }
    strcpy(resume->education, token);

    // Experience
    token = strtok(NULL, ",");
    if (token == NULL) {
        return -1;
    }
    strcpy(resume->experience, token);

    return 0;
}

int main() {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    struct Resume resume;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return -1;
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        if (parseResume(line, &resume) == 0) {
            printf("Name: %s\n", resume.name);
            printf("Email: %s\n", resume.email);
            printf("Phone: %s\n", resume.phone);
            printf("Address: %s\n", resume.address);
            printf("Education: %s\n", resume.education);
            printf("Experience: %s\n\n", resume.experience);
        }
    }

    fclose(fp);

    return 0;
}