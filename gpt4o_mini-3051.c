//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_SIZE 1024
#define MAX_NAME_SIZE 100
#define MAX_EMAIL_SIZE 100
#define MAX_PHONE_SIZE 15
#define MAX_EXPERIENCE_SIZE 5
#define MAX_EDUCATION_SIZE 5

typedef struct {
    char name[MAX_NAME_SIZE];
    char email[MAX_EMAIL_SIZE];
    char phone[MAX_PHONE_SIZE];
    char experience[MAX_EXPERIENCE_SIZE][MAX_RESUME_SIZE];
    char education[MAX_EDUCATION_SIZE][MAX_RESUME_SIZE];
    int exp_count;
    int edu_count;
} Resume;

void initialize_resume(Resume *resume) {
    memset(resume, 0, sizeof(Resume));
    resume->exp_count = 0;
    resume->edu_count = 0;
}

void parse_resume(const char *resume_text, Resume *resume) {
    char *line;
    char *text_copy = strdup(resume_text);
    line = strtok(text_copy, "\n");

    int state = 0; // 0: Name, 1: Email, 2: Phone, 3: Experience, 4: Education
    
    while (line != NULL) {
        switch (state) {
            case 0:
                strncpy(resume->name, line, MAX_NAME_SIZE - 1);
                state++;
                break;
            case 1:
                strncpy(resume->email, line, MAX_EMAIL_SIZE - 1);
                state++;
                break;
            case 2:
                strncpy(resume->phone, line, MAX_PHONE_SIZE - 1);
                state++;
                break;
            case 3:
                if (resume->exp_count < MAX_EXPERIENCE_SIZE) {
                    strncpy(resume->experience[resume->exp_count], line, MAX_RESUME_SIZE - 1);
                    resume->exp_count++;
                }
                break;
            case 4:
                if (resume->edu_count < MAX_EDUCATION_SIZE) {
                    strncpy(resume->education[resume->edu_count], line, MAX_RESUME_SIZE - 1);
                    resume->edu_count++;
                }
                break;
        }
        line = strtok(NULL, "\n");
    }

    free(text_copy);
}

void print_resume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    
    printf("\nExperience:\n");
    for (int i = 0; i < resume->exp_count; i++) {
        printf(" - %s\n", resume->experience[i]);
    }

    printf("\nEducation:\n");
    for (int i = 0; i < resume->edu_count; i++) {
        printf(" - %s\n", resume->education[i]);
    }
}

int main() {
    Resume resume;
    initialize_resume(&resume);

    const char *sample_resume = 
        "John Doe\n"
        "john.doe@example.com\n"
        "(123) 456-7890\n"
        "Software Engineer at XYZ Corp (2019-Present)\n"
        "Intern at ABC Inc (2018)\n"
        "Worked on various academic projects.\n"
        "Bachelor of Science in Computer Science, University of Example (2018)\n"
        "Associate Degree in Information Technology, Example Community College (2016)\n";

    parse_resume(sample_resume, &resume);
    print_resume(&resume);
    
    return 0;
}