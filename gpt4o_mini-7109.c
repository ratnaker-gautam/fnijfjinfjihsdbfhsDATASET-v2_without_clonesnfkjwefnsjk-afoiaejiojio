//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUMES 100

typedef struct {
    char name[MAX_LINE_LENGTH];
    char email[MAX_LINE_LENGTH];
    char phone[MAX_LINE_LENGTH];
    char experience[MAX_LINE_LENGTH];
    char education[MAX_LINE_LENGTH];
    char skills[MAX_LINE_LENGTH];
} Resume;

void parse_resume(const char *line, Resume *resume) {
    if (strstr(line, "Name:") == line) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:") == line) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:") == line) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Experience:") == line) {
        sscanf(line, "Experience: %[^\n]", resume->experience);
    } else if (strstr(line, "Education:") == line) {
        sscanf(line, "Education: %[^\n]", resume->education);
    } else if (strstr(line, "Skills:") == line) {
        sscanf(line, "Skills: %[^\n]", resume->skills);
    }
}

void print_resume(const Resume *resume) {
    printf("=== Resume ===\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);
    printf("Skills: %s\n", resume->skills);
    printf("===================\n\n");
}

int main(void) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    file = fopen("resumes.txt", "r");
    if (!file) {
        fprintf(stderr, "Could not open file 'resumes.txt'\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '\n') {
            resume_count++;
            continue;
        }
        if (resume_count < MAX_RESUMES) {
            parse_resume(line, &resumes[resume_count]);
        }
    }
    fclose(file);

    for (int i = 0; i <= resume_count; i++) {
        print_resume(&resumes[i]);
    }

    return 0;
}