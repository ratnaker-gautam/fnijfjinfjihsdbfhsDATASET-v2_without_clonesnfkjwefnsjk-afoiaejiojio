//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Resume {
    char name[100];
    char phone[20];
    char email[50];
};

struct Resume* parseResume(FILE* resumeFile) {
    struct Resume* resume = NULL;
    char line[1000];
    char* fields[3];

    while (fgets(line, sizeof(line), resumeFile)!= NULL) {
        char* name = strtok(line, ":");
        char* phone = strtok(NULL, ":");
        char* email = strtok(NULL, ":");

        if (name!= NULL && phone!= NULL && email!= NULL) {
            fields[0] = name;
            fields[1] = phone;
            fields[2] = email;
            resume = malloc(sizeof(struct Resume));
            strcpy(resume->name, name);
            strcpy(resume->phone, phone);
            strcpy(resume->email, email);
        }
    }

    return resume;
}

int main() {
    FILE* resumeFile = fopen("resume.txt", "r");
    if (resumeFile == NULL) {
        fprintf(stderr, "Error opening file.\n");
        return 1;
    }

    struct Resume* resume = parseResume(resumeFile);
    if (resume == NULL) {
        fprintf(stderr, "Error parsing resume.\n");
        return 1;
    }

    printf("Name: %s\n", resume->name);
    printf("Phone: %s\n", resume->phone);
    printf("Email: %s\n", resume->email);

    free(resume);
    fclose(resumeFile);
    return 0;
}