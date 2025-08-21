//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char* name;
    char* email;
    char* phone;
    char* experience;
    char* education;
    char* skills;
} Resume;

void parse_resume(char* filename, Resume* resume) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        if (strstr(line, "Name:") != NULL) {
            resume->name = strdup(line + 5);
        } else if (strstr(line, "Email:") != NULL) {
            resume->email = strdup(line + 6);
        } else if (strstr(line, "Phone:") != NULL) {
            resume->phone = strdup(line + 6);
        } else if (strstr(line, "Experience:") != NULL) {
            resume->experience = strdup(line + 10);
        } else if (strstr(line, "Education:") != NULL) {
            resume->education = strdup(line + 10);
        } else if (strstr(line, "Skills:") != NULL) {
            resume->skills = strdup(line + 6);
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
    printf("Experience: %s\n", resume.experience);
    printf("Education: %s\n", resume.education);
    printf("Skills: %s\n", resume.skills);

    return 0;
}