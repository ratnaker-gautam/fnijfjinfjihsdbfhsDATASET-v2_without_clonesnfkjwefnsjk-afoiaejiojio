//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: modular
// resume_parser.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_SKILL_LEN 50
#define MAX_EXPERIENCE_LEN 50
#define MAX_EDUCATION_LEN 50

// Struct to store parsed resume data
struct ResumeData {
    char name[MAX_NAME_LEN];
    char skills[MAX_SKILL_LEN];
    char experience[MAX_EXPERIENCE_LEN];
    char education[MAX_EDUCATION_LEN];
};

// Function to parse resume data
void parseResume(char *resume_text, struct ResumeData *data) {
    // Split resume text into lines
    char *line = strtok(resume_text, "\n");

    // Parse name
    strcpy(data->name, line);

    // Parse skills
    line = strtok(NULL, "\n");
    strcpy(data->skills, line);

    // Parse experience
    line = strtok(NULL, "\n");
    strcpy(data->experience, line);

    // Parse education
    line = strtok(NULL, "\n");
    strcpy(data->education, line);
}

// Function to print parsed resume data
void printResumeData(struct ResumeData *data) {
    printf("Name: %s\n", data->name);
    printf("Skills: %s\n", data->skills);
    printf("Experience: %s\n", data->experience);
    printf("Education: %s\n", data->education);
}

int main() {
    // Resume text
    char resume_text[] = "John Doe\n"
                        "Java, Python, C\n"
                        "5 years of experience\n"
                        "Bachelor's degree in Computer Science\n";

    // Create ResumeData struct
    struct ResumeData data;

    // Parse resume text
    parseResume(resume_text, &data);

    // Print parsed resume data
    printResumeData(&data);

    return 0;
}