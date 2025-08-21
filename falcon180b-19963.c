//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    char name[MAX_LINE_LENGTH];
    char phone[MAX_LINE_LENGTH];
    char email[MAX_LINE_LENGTH];
    char address[MAX_LINE_LENGTH];
    char education[MAX_LINE_LENGTH];
    char experience[MAX_LINE_LENGTH];
} Resume;

void parseResume(Resume* resume, char* line) {
    if (strcmp(line, "Name:") == 0) {
        strcpy(resume->name, line + strlen("Name:"));
    } else if (strcmp(line, "Phone:") == 0) {
        strcpy(resume->phone, line + strlen("Phone:"));
    } else if (strcmp(line, "Email:") == 0) {
        strcpy(resume->email, line + strlen("Email:"));
    } else if (strcmp(line, "Address:") == 0) {
        strcpy(resume->address, line + strlen("Address:"));
    } else if (strcmp(line, "Education:") == 0) {
        strcpy(resume->education, line + strlen("Education:"));
    } else if (strcmp(line, "Experience:") == 0) {
        strcpy(resume->experience, line + strlen("Experience:"));
    }
}

int main() {
    FILE* file;
    char line[MAX_LINE_LENGTH];
    Resume resume;

    file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        parseResume(&resume, line);
    }

    printf("Name: %s\n", resume.name);
    printf("Phone: %s\n", resume.phone);
    printf("Email: %s\n", resume.email);
    printf("Address: %s\n", resume.address);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);

    fclose(file);
    return 0;
}