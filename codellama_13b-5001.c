//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_SKILLS_LENGTH 100
#define MAX_EXPERIENCE_LENGTH 50
#define MAX_EDUCATION_LENGTH 50

struct Resume {
    char name[MAX_NAME_LENGTH];
    char skills[MAX_SKILLS_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
};

void parse_resume(char *resume_text, struct Resume *resume) {
    // Split the resume text into lines
    char *line = strtok(resume_text, "\n");

    // Parse the name
    strcpy(resume->name, line);

    // Parse the skills
    line = strtok(NULL, "\n");
    strcpy(resume->skills, line);

    // Parse the experience
    line = strtok(NULL, "\n");
    strcpy(resume->experience, line);

    // Parse the education
    line = strtok(NULL, "\n");
    strcpy(resume->education, line);
}

int main() {
    // Sample resume text
    char resume_text[] = "John Doe\n"
                        "Skills: C++, Java, Python\n"
                        "Experience: 5 years\n"
                        "Education: Bachelor's degree in Computer Science";

    // Create a resume struct to store the parsed data
    struct Resume resume;

    // Parse the resume text
    parse_resume(resume_text, &resume);

    // Print the parsed data
    printf("Name: %s\n", resume.name);
    printf("Skills: %s\n", resume.skills);
    printf("Experience: %s\n", resume.experience);
    printf("Education: %s\n", resume.education);

    return 0;
}