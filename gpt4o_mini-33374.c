//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 50
#define MAX_PHONE_LENGTH 15
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }
    
    char line[256];
    resume->skill_count = 0;
    
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Skills:")) {
            char *token = strtok(line + strlen("Skills: "), ",");
            while (token != NULL && resume->skill_count < MAX_SKILLS) {
                sscanf(token, "%s", resume->skills[resume->skill_count++]);
                token = strtok(NULL, ",");
            }
        }
    }
    
    fclose(file);
}

void print_resume(const Resume *resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i != resume->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\n\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_files>\n", argv[0]);
        return 1;
    }
    
    Resume resumes[MAX_RESUMES];
    int total_resumes = 0;

    for (int i = 1; i < argc && total_resumes < MAX_RESUMES; i++) {
        printf("Parsing resume from file: %s\n", argv[i]);
        parse_resume(argv[i], &resumes[total_resumes]);
        total_resumes++;
    }

    printf("Parsed %d resumes.\n", total_resumes);
    
    for (int i = 0; i < total_resumes; i++) {
        print_resume(&resumes[i]);
    }

    return 0;
}