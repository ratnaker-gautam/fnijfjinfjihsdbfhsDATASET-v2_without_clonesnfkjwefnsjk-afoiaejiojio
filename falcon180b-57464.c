//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *name;
    char *address;
    char *phone_number;
    char *email;
    char *education;
    char *work_experience;
} Resume;

Resume parse_resume(char *resume_text) {
    char *token;
    int num_words = 0;
    int i = 0;
    Resume resume;

    resume.name = malloc(MAX_WORD_LENGTH * sizeof(char));
    resume.address = malloc(MAX_WORD_LENGTH * sizeof(char));
    resume.phone_number = malloc(MAX_WORD_LENGTH * sizeof(char));
    resume.email = malloc(MAX_WORD_LENGTH * sizeof(char));
    resume.education = malloc(MAX_WORD_LENGTH * sizeof(char));
    resume.work_experience = malloc(MAX_WORD_LENGTH * sizeof(char));

    token = strtok(resume_text, " \t\n\r\f,.!?;:");
    while (token!= NULL) {
        if (num_words == 0) {
            strcpy(resume.name, token);
        } else if (num_words == 1) {
            strcpy(resume.address, token);
        } else if (num_words == 2) {
            strcpy(resume.phone_number, token);
        } else if (num_words == 3) {
            strcpy(resume.email, token);
        } else if (num_words == 4) {
            strcpy(resume.education, token);
        } else if (num_words == 5) {
            strcpy(resume.work_experience, token);
        }
        num_words++;
        token = strtok(NULL, " \t\n\r\f,.!?;:");
    }

    return resume;
}

void print_resume(Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Phone Number: %s\n", resume.phone_number);
    printf("Email: %s\n", resume.email);
    printf("Education: %s\n", resume.education);
    printf("Work Experience: %s\n", resume.work_experience);
}

int main() {
    char *resume_text = "John Doe 123 Main St. 555-1234 john.doe@example.com BS in Computer Science 5 years at Google";
    Resume resume = parse_resume(resume_text);
    print_resume(resume);
    return 0;
}