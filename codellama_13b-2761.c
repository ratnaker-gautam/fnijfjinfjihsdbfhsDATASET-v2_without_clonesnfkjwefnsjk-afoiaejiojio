//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_RESUME_SIZE 1024

typedef struct {
    char* name;
    char* email;
    char* phone;
    char* skills;
} Resume;

void parse_resume(const char* filepath, Resume* resume) {
    FILE* file = fopen(filepath, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        // Parse name
        if (strstr(line, "Name:") != NULL) {
            resume->name = strtok(line, " ");
        }
        // Parse email
        if (strstr(line, "Email:") != NULL) {
            resume->email = strtok(NULL, " ");
        }
        // Parse phone
        if (strstr(line, "Phone:") != NULL) {
            resume->phone = strtok(NULL, " ");
        }
        // Parse skills
        if (strstr(line, "Skills:") != NULL) {
            resume->skills = strtok(NULL, " ");
        }
    }
    fclose(file);
}

int main() {
    Resume resume;
    parse_resume("resume.txt", &resume);
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Skills: %s\n", resume.skills);
    return 0;
}