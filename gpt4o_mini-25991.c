//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LEN 512
#define NAME_LEN 100
#define EMAIL_LEN 100
#define PHONE_LEN 20
#define SKILL_LEN 50
#define EXPERIENCE_LEN 300

typedef struct {
    char name[NAME_LEN];
    char email[EMAIL_LEN];
    char phone[PHONE_LEN];
    char skills[MAX_RESUMES][SKILL_LEN];
    int skill_count;
    char experience[EXPERIENCE_LEN];
} Resume;

void init_resume(Resume *resume) {
    memset(resume, 0, sizeof(Resume));
}

void parse_line(char *line, Resume *resume) {
    if (strncmp(line, "Name:", 5) == 0) {
        strncpy(resume->name, line + 5, NAME_LEN - 1);
    } else if (strncmp(line, "Email:", 6) == 0) {
        strncpy(resume->email, line + 6, EMAIL_LEN - 1);
    } else if (strncmp(line, "Phone:", 6) == 0) {
        strncpy(resume->phone, line + 6, PHONE_LEN - 1);
    } else if (strncmp(line, "Skills:", 7) == 0) {
        char *skill = strtok(line + 7, ",");
        while (skill != NULL && resume->skill_count < MAX_RESUMES) {
            strncpy(resume->skills[resume->skill_count], skill, SKILL_LEN - 1);
            resume->skill_count++;
            skill = strtok(NULL, ",");
        }
    } else if (strncmp(line, "Experience:", 11) == 0) {
        strncpy(resume->experience, line + 11, EXPERIENCE_LEN - 1);
    }
}

void display_resume(const Resume *resume) {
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
    printf("\nExperience: %s\n", resume->experience);
}

int main() {
    FILE *file;
    Resume resumes[MAX_RESUMES];
    int resume_count = 0;
    char line[MAX_LEN];

    // Future vision: Open a telepathically linked cloud storage for resumes
    file = fopen("resumes.txt", "r");
    if (!file) {
        fprintf(stderr, "Could not open the resume file.\n");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), file) && resume_count < MAX_RESUMES) {
        if (line[0] == '\n') continue; // Skip empty lines
        if (resume_count == 0 || strncmp(line, "Name:", 5) == 0) {
            if (resume_count > 0) {
                display_resume(&resumes[resume_count - 1]);
            }
            init_resume(&resumes[resume_count]);
            resume_count++;
        }
        parse_line(line, &resumes[resume_count - 1]);
    }
    // Display the last resume if not already displayed
    if (resume_count > 0) {
        display_resume(&resumes[resume_count - 1]);
    }

    fclose(file);
    return EXIT_SUCCESS;
}