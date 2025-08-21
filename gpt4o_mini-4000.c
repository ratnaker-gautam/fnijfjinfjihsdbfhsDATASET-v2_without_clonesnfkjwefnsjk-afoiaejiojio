//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUMES 100

typedef struct {
    char name[100];
    char email[100];
    char phone[15];
    char skills[5][50]; // Max 5 skills
    char education[5][100]; // Max 5 education entries
    int skill_count;
    int education_count;
} Resume;

void print_resume(const Resume* resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("  - %s\n", resume->skills[i]);
    }
    printf("Education:\n");
    for (int i = 0; i < resume->education_count; i++) {
        printf("  - %s\n", resume->education[i]);
    }
    printf("\n");
}

void parse_resume(const char* filename, Resume* resume) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    resume->skill_count = 0;
    resume->education_count = 0;

    while (fgets(line, sizeof(line), file)) {
        // Remove newline character
        line[strcspn(line, "\n")] = 0;

        // Parse different parts of the resume
        if (strstr(line, "Name:") == line) {
            strcpy(resume->name, line + 5);
        } else if (strstr(line, "Email:") == line) {
            strcpy(resume->email, line + 6);
        } else if (strstr(line, "Phone:") == line) {
            strcpy(resume->phone, line + 6);
        } else if (strstr(line, "Skills:") == line) {
            char* token = strtok(line + 7, ", ");
            while (token != NULL && resume->skill_count < 5) {
                strcpy(resume->skills[resume->skill_count++], token);
                token = strtok(NULL, ", ");
            }
        } else if (strstr(line, "Education:") == line) {
            char* token = strtok(line + 11, ", ");
            while (token != NULL && resume->education_count < 5) {
                strcpy(resume->education[resume->education_count++], token);
                token = strtok(NULL, ", ");
            }
        }
    }

    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resume_file1> <resume_file2> ...\n", argv[0]);
        return 1;
    }

    Resume resumes[MAX_RESUMES];
    int num_resumes = 0;

    for (int i = 1; i < argc; i++) {
        if (num_resumes >= MAX_RESUMES) {
            printf("Maximum number of resumes reached.\n");
            break;
        }

        printf("Parsing resume from file: %s\n", argv[i]);
        parse_resume(argv[i], &resumes[num_resumes]);
        num_resumes++;
    }

    printf("\nParsed Resumes:\n");
    for (int i = 0; i < num_resumes; i++) {
        printf("=== Resume %d ===\n", i + 1);
        print_resume(&resumes[i]);
    }

    return 0;
}