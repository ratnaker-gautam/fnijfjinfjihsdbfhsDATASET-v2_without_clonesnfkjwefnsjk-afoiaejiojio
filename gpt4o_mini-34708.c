//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 512
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 20
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void initialize_resume(Resume *resume) {
    strcpy(resume->name, "Not provided");
    strcpy(resume->email, "Not provided");
    strcpy(resume->phone, "Not provided");
    resume->skill_count = 0;
}

void parse_line(const char *line, Resume *resume) {
    if (strncmp(line, "Name:", 5) == 0) {
        sscanf(line + 5, " %[^\n]", resume->name);
    } else if (strncmp(line, "Email:", 6) == 0) {
        sscanf(line + 6, " %[^\n]", resume->email);
    } else if (strncmp(line, "Phone:", 6) == 0) {
        sscanf(line + 6, " %[^\n]", resume->phone);
    } else if (strncmp(line, "Skill:", 6) == 0) {
        if (resume->skill_count < MAX_SKILLS) {
            sscanf(line + 6, " %[^\n]", resume->skills[resume->skill_count]);
            resume->skill_count++;
        }
    }
}

void display_resume(const Resume *resume) {
    printf("------- Resume -------\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("- %s\n", resume->skills[i]);
    }
    printf("----------------------\n");
}

void parse_resume_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    
    if (!file) {
        perror("Error opening file");
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    Resume resume;
    initialize_resume(&resume);
    
    while (fgets(line, sizeof(line), file)) {
        parse_line(line, &resume);
    }
    
    fclose(file);
    display_resume(&resume);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file.txt>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    printf("🚀 Welcome to the Amazing Resume Parser! 🎉\n");
    parse_resume_file(argv[1]);
    
    return 0;
}