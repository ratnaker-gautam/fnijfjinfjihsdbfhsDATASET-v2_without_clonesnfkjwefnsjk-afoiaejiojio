//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char skills[MAX_SKILLS][30];
    int skill_count;
} Resume;

void parse_resume(const char* filename, Resume* resume) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line + 5, " %[^\n]", resume->name);
        } else if (strncmp(line, "Email:", 6) == 0) {
            sscanf(line + 6, " %[^\n]", resume->email);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            sscanf(line + 6, " %[^\n]", resume->phone);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            char* token = strtok(line + 7, ",");
            resume->skill_count = 0;
            while (token != NULL && resume->skill_count < MAX_SKILLS) {
                sscanf(token, " %[^\n]", resume->skills[resume->skill_count]);
                resume->skill_count++;
                token = strtok(NULL, ",");
            }
        }
    }

    fclose(file);
}

void display_resume(const Resume* resume) {
    printf("\n--- Resume Details ---\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\n-----------------------\n");
}

int main() {
    Resume resume;
    resume.skill_count = 0;

    const char* filename = "resume.txt"; // File where the resume will be stored
    parse_resume(filename, &resume);
    display_resume(&resume);

    return 0;
}