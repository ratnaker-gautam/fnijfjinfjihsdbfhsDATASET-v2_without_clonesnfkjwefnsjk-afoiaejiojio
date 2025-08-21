//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_SKILLS 10
#define MAX_RESUME_LENGTH 1024

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_NAME_LENGTH];
    int skill_count;
    char education[MAX_RESUME_LENGTH];
    char experience[MAX_RESUME_LENGTH];
} Resume;

void initialize_resume(Resume *resume) {
    memset(resume, 0, sizeof(Resume));
}

void parse_name(char *line, Resume *resume) {
    strncpy(resume->name, line + 6, MAX_NAME_LENGTH);
    resume->name[strcspn(resume->name, "\n")] = 0;  // Remove newline
}

void parse_email(char *line, Resume *resume) {
    strncpy(resume->email, line + 7, MAX_EMAIL_LENGTH);
    resume->email[strcspn(resume->email, "\n")] = 0;  // Remove newline
}

void parse_phone(char *line, Resume *resume) {
    strncpy(resume->phone, line + 7, MAX_PHONE_LENGTH);
    resume->phone[strcspn(resume->phone, "\n")] = 0;  // Remove newline
}

void parse_skills(char *line, Resume *resume) {
    char *token = strtok(line + 8, ",");
    while (token != NULL && resume->skill_count < MAX_SKILLS) {
        strncpy(resume->skills[resume->skill_count], token, MAX_NAME_LENGTH);
        resume->skills[resume->skill_count][strcspn(resume->skills[resume->skill_count], "\n")] = 0;  // Remove newline
        resume->skill_count++;
        token = strtok(NULL, ",");
    }
}

void parse_education(char *line, Resume *resume) {
    strncat(resume->education, line + 10, MAX_RESUME_LENGTH);
}

void parse_experience(char *line, Resume *resume) {
    strncat(resume->experience, line + 11, MAX_RESUME_LENGTH);
}

void display_resume(Resume *resume) {
    printf("Resume Details:\n");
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
    printf("\nEducation: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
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

    Resume resume;
    initialize_resume(&resume);
    char line[MAX_RESUME_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Name: ", 6) == 0) {
            parse_name(line, &resume);
        } else if (strncmp(line, "Email: ", 7) == 0) {
            parse_email(line, &resume);
        } else if (strncmp(line, "Phone: ", 7) == 0) {
            parse_phone(line, &resume);
        } else if (strncmp(line, "Skills: ", 8) == 0) {
            parse_skills(line, &resume);
        } else if (strncmp(line, "Education: ", 11) == 0) {
            parse_education(line, &resume);
        } else if (strncmp(line, "Experience: ", 12) == 0) {
            parse_experience(line, &resume);
        }
    }

    fclose(file);
    display_resume(&resume);
    return EXIT_SUCCESS;
}