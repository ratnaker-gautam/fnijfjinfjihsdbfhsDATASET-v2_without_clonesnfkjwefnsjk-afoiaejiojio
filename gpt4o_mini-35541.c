//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 50
#define MAX_PHONE_LEN 15
#define MAX_SKILLS 10
#define MAX_SKILL_LEN 30

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    char phone[MAX_PHONE_LEN];
    char skills[MAX_SKILLS][MAX_SKILL_LEN];
    int skill_count;
} Resume;

void parse_resume(char *file_path, Resume *resume) {
    FILE *file = fopen(file_path, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    // Reset resume
    memset(resume, 0, sizeof(Resume));
    
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Name: ", 6) == 0) {
            strncpy(resume->name, line + 6, MAX_NAME_LEN - 1);
            resume->name[strcspn(resume->name, "\n")] = 0; // Remove newline
        } else if (strncmp(line, "Email: ", 7) == 0) {
            strncpy(resume->email, line + 7, MAX_EMAIL_LEN - 1);
            resume->email[strcspn(resume->email, "\n")] = 0;
        } else if (strncmp(line, "Phone: ", 7) == 0) {
            strncpy(resume->phone, line + 7, MAX_PHONE_LEN - 1);
            resume->phone[strcspn(resume->phone, "\n")] = 0;
        } else if (strncmp(line, "Skills: ", 8) == 0) {
            char *skill = strtok(line + 8, ",");
            while (skill != NULL && resume->skill_count < MAX_SKILLS) {
                strncpy(resume->skills[resume->skill_count], skill, MAX_SKILL_LEN - 1);
                resume->skills[resume->skill_count][MAX_SKILL_LEN - 1] = '\0'; // Ensure null termination
                resume->skill_count++;
                skill = strtok(NULL, ",");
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
        printf("%s%s", resume->skills[i], (i < resume->skill_count - 1) ? ", " : "\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resume;
    parse_resume(argv[1], &resume);
    
    print_resume(&resume);

    return EXIT_SUCCESS;
}