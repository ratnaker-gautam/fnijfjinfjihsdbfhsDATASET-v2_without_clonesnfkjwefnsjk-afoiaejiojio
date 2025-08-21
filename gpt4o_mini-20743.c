//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_RESUMES 100
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

void parse_resume(const char* filename, Resume* resumes, int* resume_count) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Cannot open file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int count = 0;

    while (fgets(line, sizeof(line), file) && count < MAX_RESUMES) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line + 5, "%[^\n]", resumes[count].name);
        } else if (strncmp(line, "Email:", 6) == 0) {
            sscanf(line + 6, "%[^\n]", resumes[count].email);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            char* token = strtok(line + 7, ",");
            resumes[count].skill_count = 0;
            while (token != NULL && resumes[count].skill_count < MAX_SKILLS) {
                sscanf(token, "%[^\n]", resumes[count].skills[resumes[count].skill_count]);
                resumes[count].skill_count++;
                token = strtok(NULL, ",");
            }
            count++;
        }
    }

    *resume_count = count;
    fclose(file);
}

void print_resumes(Resume* resumes, int resume_count) {
    printf("\nParsed Resumes:\n");
    for (int i = 0; i < resume_count; i++) {
        printf("Resume #%d:\n", i + 1);
        printf("Name: %s\n", resumes[i].name);
        printf("Email: %s\n", resumes[i].email);
        printf("Skills: ");
        for (int j = 0; j < resumes[i].skill_count; j++) {
            printf("%s", resumes[i].skills[j]);
            if (j < resumes[i].skill_count - 1) {
                printf(", ");
            }
        }
        printf("\n\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    parse_resume(argv[1], resumes, &resume_count);
    print_resumes(resumes, resume_count);

    // Mind-bending section: Sorting resumes based on the number of skills
    for (int i = 0; i < resume_count - 1; i++) {
        for (int j = i + 1; j < resume_count; j++) {
            if (resumes[i].skill_count < resumes[j].skill_count) {
                Resume temp = resumes[i];
                resumes[i] = resumes[j];
                resumes[j] = temp;
            }
        }
    }

    printf("\nSorted Resumes based on Skill Count:\n");
    print_resumes(resumes, resume_count);

    return EXIT_SUCCESS;
}