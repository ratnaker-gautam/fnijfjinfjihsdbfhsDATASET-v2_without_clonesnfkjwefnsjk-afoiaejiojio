//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10

typedef struct {
    char name[100];
    char email[100];
    char phone[20];
    char skills[MAX_SKILLS][50];
    int skill_count;
} Resume;

void parse_resume(const char* filename, Resume* resume) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    resume->skill_count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Skills:")) {
            char* skill = strtok(line + 7, ",");
            while (skill && resume->skill_count < MAX_SKILLS) {
                sscanf(skill, " %[^\n]", resume->skills[resume->skill_count++]);
                skill = strtok(NULL, ",");
            }
        }
    }

    fclose(file);
}

void display_resume(const Resume* resume) {
    printf("=================================\n");
    printf("Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
    printf("=================================\n");
}

void display_all_resumes(const char* filenames[], int count) {
    for (int i = 0; i < count; i++) {
        Resume resume;
        parse_resume(filenames[i], &resume);
        display_resume(&resume);
    }
}

int main() {
    const char* filenames[MAX_RESUMES] = {
        "resume1.txt",
        "resume2.txt",
        "resume3.txt"
    };

    int resume_count = 3;

    display_all_resumes(filenames, resume_count);

    return 0;
}