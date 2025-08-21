//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_SKILLS 10
#define MAX_COMPANIES 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_LINE_LENGTH];
    int skill_count;
    char work_experience[MAX_COMPANIES][MAX_LINE_LENGTH];
    int company_count;
} Resume;

void parse_resume(FILE *file, Resume *resume) {
    char line[MAX_LINE_LENGTH];
    resume->skill_count = 0;
    resume->company_count = 0;

    while (fgets(line, sizeof(line), file)) {
        // Parse name
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "Name: %[^\n]", resume->name);
            continue;
        }
        // Parse email
        if (strstr(line, "Email:") != NULL) {
            sscanf(line, "Email: %[^\n]", resume->email);
            continue;
        }
        // Parse phone
        if (strstr(line, "Phone:") != NULL) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
            continue;
        }
        // Parse skills
        if (strstr(line, "Skills:") != NULL) {
            char *token = strtok(line + 7, ","); // Skip "Skills: "
            while (token != NULL && resume->skill_count < MAX_SKILLS) {
                sscanf(token, " %s", resume->skills[resume->skill_count]);
                resume->skill_count++;
                token = strtok(NULL, ",");
            }
            continue;
        }
        // Parse companies
        if (strstr(line, "Experience:") != NULL) {
            char *token = strtok(line + 12, ","); // Skip "Experience: "
            while (token != NULL && resume->company_count < MAX_COMPANIES) {
                sscanf(token, " %s", resume->work_experience[resume->company_count]);
                resume->company_count++;
                token = strtok(NULL, ",");
            }
        }
    }
}

void print_resume(const Resume *resume) {
    printf("Resume Information:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);

    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }

    printf("Work Experience:\n");
    for (int i = 0; i < resume->company_count; i++) {
        printf(" - %s\n", resume->work_experience[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    while (resume_count < MAX_RESUMES) {
        Resume new_resume;
        parse_resume(file, &new_resume);
        
        if (strlen(new_resume.name) == 0) break; // Stop parsing if no name is found
    
        resumes[resume_count++] = new_resume;
    }
    fclose(file);

    for (int i = 0; i < resume_count; i++) {
        print_resume(&resumes[i]);
        printf("\n");
    }

    return EXIT_SUCCESS;
}