//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 100
#define MAX_WORD 50

typedef struct {
    char name[MAX_WORD];
    char email[MAX_WORD];
    char phone[MAX_WORD];
    char address[MAX_LINE];
} Resume;

void parseResume(Resume *resume, char *line) {
    char *token = strtok(line, ":");
    while (token!= NULL) {
        if (strcmp(token, "Name") == 0) {
            strcpy(resume->name, strtok(NULL, ":"));
        } else if (strcmp(token, "Email") == 0) {
            strcpy(resume->email, strtok(NULL, ":"));
        } else if (strcmp(token, "Phone") == 0) {
            strcpy(resume->phone, strtok(NULL, ":"));
        } else if (strcmp(token, "Address") == 0) {
            strcpy(resume->address, strtok(NULL, ":"));
        }
        token = strtok(NULL, ":");
    }
}

void printResume(Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
}

int main() {
    FILE *file;
    char line[MAX_LINE];
    Resume resume;
    file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }
    while (fgets(line, MAX_LINE, file)!= NULL) {
        parseResume(&resume, line);
    }
    fclose(file);
    printResume(&resume);
    return 0;
}