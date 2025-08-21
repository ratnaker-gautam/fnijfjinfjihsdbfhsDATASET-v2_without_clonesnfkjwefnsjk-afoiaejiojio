//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Resume {
    char name[100];
    char email[100];
    char phone[20];
    char address[100];
    char education[100];
    char skills[100];
};

void parseResume(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Cannot open file '%s'\n", filename);
        return;
    }

    struct Resume resume;

    char line[1000];
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \t\n\r");
        while (token!= NULL) {
            if (strcmp(token, "Name:") == 0) {
                fgets(resume.name, sizeof(resume.name), file);
                token = strtok(NULL, " \t\n\r");
            } else if (strcmp(token, "Email:") == 0) {
                fgets(resume.email, sizeof(resume.email), file);
                token = strtok(NULL, " \t\n\r");
            } else if (strcmp(token, "Phone:") == 0) {
                fgets(resume.phone, sizeof(resume.phone), file);
                token = strtok(NULL, " \t\n\r");
            } else if (strcmp(token, "Address:") == 0) {
                fgets(resume.address, sizeof(resume.address), file);
                token = strtok(NULL, " \t\n\r");
            } else if (strcmp(token, "Education:") == 0) {
                fgets(resume.education, sizeof(resume.education), file);
                token = strtok(NULL, " \t\n\r");
            } else if (strcmp(token, "Skills:") == 0) {
                fgets(resume.skills, sizeof(resume.skills), file);
                token = strtok(NULL, " \t\n\r");
            } else {
                token = strtok(NULL, " \t\n\r");
            }
        }
    }

    fclose(file);

    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Education: %s\n", resume.education);
    printf("Skills: %s\n", resume.skills);
}

int main() {
    parseResume("resume.txt");
    return 0;
}