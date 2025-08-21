//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 512
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 20
#define MAX_SKILLS 10
#define MAX_EDUCATION 5
#define MAX_EXPERIENCE 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_LINE_LENGTH];
    int skill_count;
    char education[MAX_EDUCATION][MAX_LINE_LENGTH];
    int education_count;
    char experience[MAX_EXPERIENCE][MAX_LINE_LENGTH];
    int experience_count;
} Resume;

void parse_line(char *line, Resume *resume) {
    if (strstr(line, "Name:")) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:")) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:")) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Skills:")) {
        char *token = strtok(line + 7, ",");
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            strcpy(resume->skills[resume->skill_count], token);
            resume->skill_count++;
            token = strtok(NULL, ",");
        }
    } else if (strstr(line, "Education:")) {
        char *token = strtok(line + 11, ",");
        while (token != NULL && resume->education_count < MAX_EDUCATION) {
            strcpy(resume->education[resume->education_count], token);
            resume->education_count++;
            token = strtok(NULL, ",");
        }
    } else if (strstr(line, "Experience:")) {
        char *token = strtok(line + 12, ".");
        while (token != NULL && resume->experience_count < MAX_EXPERIENCE) {
            strcpy(resume->experience[resume->experience_count], token);
            resume->experience_count++;
            token = strtok(NULL, ".");
        }
    }
}

void parse_resume_file(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_line(line, resume);
    }

    fclose(file);
}

void print_resume(const Resume *resume) {
    printf("----- Resume -----\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);

    printf("\nSkills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("- %s\n", resume->skills[i]);
    }

    printf("\nEducation:\n");
    for (int i = 0; i < resume->education_count; i++) {
        printf("- %s\n", resume->education[i]);
    }

    printf("\nExperience:\n");
    for (int i = 0; i < resume->experience_count; i++) {
        printf("- %s\n", resume->experience[i]);
    }
    printf("------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    parse_resume_file(argv[1], &resumes[resume_count]);
    resume_count++;

    for (int i = 0; i < resume_count; i++) {
        print_resume(&resumes[i]);
    }

    return EXIT_SUCCESS;
}