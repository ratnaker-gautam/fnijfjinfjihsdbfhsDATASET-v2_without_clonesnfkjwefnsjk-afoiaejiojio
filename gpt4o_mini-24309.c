//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LENGTH 1024
#define MAX_SKILLS 20

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char phone[MAX_LENGTH];
    char skills[MAX_SKILLS][MAX_LENGTH];
    int skill_count;
} Resume;

int parse_resume(const char* filename, Resume* resume) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return -1;
    }

    char line[MAX_LENGTH];
    resume->skill_count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:") == line) {
            sscanf(line + 5, "%[^\n]", resume->name);
        } else if (strstr(line, "Email:") == line) {
            sscanf(line + 6, "%[^\n]", resume->email);
        } else if (strstr(line, "Phone:") == line) {
            sscanf(line + 6, "%[^\n]", resume->phone);
        } else if (strstr(line, "Skills:") == line) {
            char* skill = strtok(line + 7, ", ");
            while (skill != NULL && resume->skill_count < MAX_SKILLS) {
                strcpy(resume->skills[resume->skill_count], skill);
                resume->skill_count++;
                skill = strtok(NULL, ", ");
            }
        }
    }

    fclose(file);
    return 0;
}

void print_resume(const Resume* resume) {
    printf("=========== Resume ===========\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
    printf("==============================\n");
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume1.txt> <resume2.txt> ...\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    for (int i = 1; i < argc && resume_count < MAX_RESUMES; i++) {
        printf("\nProcessing %s...\n", argv[i]);
        if (parse_resume(argv[i], &resumes[resume_count]) == 0) {
            print_resume(&resumes[resume_count]);
            resume_count++;
        }
    }

    if (resume_count == 0) {
        fprintf(stderr, "No valid resumes processed.\n");
    } else {
        printf("%d resumes processed successfully.\n", resume_count);
    }

    return EXIT_SUCCESS;
}