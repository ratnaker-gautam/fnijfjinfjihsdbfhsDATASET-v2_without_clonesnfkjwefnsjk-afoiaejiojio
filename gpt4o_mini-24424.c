//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 50
#define MAX_SKILL_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void parseSkills(char *line, Resume *resume) {
    char *skill = strtok(line, ",");
    while (skill != NULL && resume->skill_count < MAX_SKILLS) {
        strncpy(resume->skills[resume->skill_count], skill, MAX_SKILL_LENGTH);
        resume->skills[resume->skill_count][MAX_SKILL_LENGTH - 1] = '\0'; // Ensuring null termination
        resume->skill_count++;
        skill = strtok(NULL, ",");
    }
}

void parseResume(FILE *file, Resume *resume) {
    char line[MAX_LINE_LENGTH];
    
    // Initialize resume fields
    memset(resume, 0, sizeof(Resume));

    while (fgets(line, sizeof(line), file)) {
        // Parse name
        if (strncmp(line, "Name: ", 6) == 0) {
            strncpy(resume->name, line + 6, MAX_NAME_LENGTH);
            resume->name[strcspn(resume->name, "\n")] = 0; // Remove newline
        }
        // Parse email
        else if (strncmp(line, "Email: ", 7) == 0) {
            strncpy(resume->email, line + 7, MAX_EMAIL_LENGTH);
            resume->email[strcspn(resume->email, "\n")] = 0; // Remove newline
        }
        // Parse skills
        else if (strncmp(line, "Skills: ", 8) == 0) {
            parseSkills(line + 8, resume);
        }
        // Stop reading if we hit a blank line (end of a resume)
        else if (line[0] == '\n') {
            break;
        }
    }
}

void printResume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\n\n");
}

void parseAllResumes(FILE *file, int *resume_count) {
    Resume resume;
    while (!feof(file)) {
        parseResume(file, &resume);
        if (strlen(resume.name) > 0) {
            printResume(&resume);
            (*resume_count)++;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open the resume file");
        return EXIT_FAILURE;
    }

    int resume_count = 0;
    parseAllResumes(file, &resume_count);

    printf("Total resumes parsed: %d\n", resume_count);
    
    fclose(file);
    return EXIT_SUCCESS;
}