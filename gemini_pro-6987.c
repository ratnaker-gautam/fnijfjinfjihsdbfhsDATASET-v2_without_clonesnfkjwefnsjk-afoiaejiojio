//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_RESUME_LENGTH 10000

typedef struct {
    char *name;
    char *email;
    char *phone_number;
    char *address;
    char *skills;
    char *education;
    char *experience;
} Resume;

Resume *parse_resume(const char *resume_text) {
    Resume *resume = malloc(sizeof(Resume));

    char *name = strtok(resume_text, "\n");
    resume->name = malloc(strlen(name) + 1);
    strcpy(resume->name, name);

    char *email = strtok(NULL, "\n");
    resume->email = malloc(strlen(email) + 1);
    strcpy(resume->email, email);

    char *phone_number = strtok(NULL, "\n");
    resume->phone_number = malloc(strlen(phone_number) + 1);
    strcpy(resume->phone_number, phone_number);

    char *address = strtok(NULL, "\n");
    resume->address = malloc(strlen(address) + 1);
    strcpy(resume->address, address);

    char *skills = strtok(NULL, "\n");
    resume->skills = malloc(strlen(skills) + 1);
    strcpy(resume->skills, skills);

    char *education = strtok(NULL, "\n");
    resume->education = malloc(strlen(education) + 1);
    strcpy(resume->education, education);

    char *experience = strtok(NULL, "\n");
    resume->experience = malloc(strlen(experience) + 1);
    strcpy(resume->experience, experience);

    return resume;
}

void print_resume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone Number: %s\n", resume->phone_number);
    printf("Address: %s\n", resume->address);
    printf("Skills: %s\n", resume->skills);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
}

int main() {
    char resume_text[] = "John Doe\njohn.doe@example.com\n555-123-4567\n123 Main Street, Anytown, CA 12345\nJava, Python, C++, SQL\nBachelor of Science in Computer Science, Anytown University, 2016\nSoftware Engineer, Anycorp, 2016-2018";

    Resume *resume = parse_resume(resume_text);
    print_resume(resume);

    free(resume->name);
    free(resume->email);
    free(resume->phone_number);
    free(resume->address);
    free(resume->skills);
    free(resume->education);
    free(resume->experience);
    free(resume);

    return 0;
}