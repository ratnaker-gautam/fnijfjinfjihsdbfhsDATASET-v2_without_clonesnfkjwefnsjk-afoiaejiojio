//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: protected
// C Resume Parsing System

#include <stdio.h>
#include <string.h>

#define MAX_RESUME_LENGTH 1000
#define MAX_NAME_LENGTH 50
#define MAX_SKILLS_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char skills[MAX_SKILLS_LENGTH];
    int experience;
} Resume;

void parse_resume(const char* resume_text, Resume* resume) {
    // Initialize the resume structure
    memset(resume, 0, sizeof(Resume));

    // Parse the resume text
    char* name_start = strstr(resume_text, "Name:");
    char* skills_start = strstr(resume_text, "Skills:");
    char* experience_start = strstr(resume_text, "Experience:");

    // Extract the name
    if (name_start != NULL) {
        char* name_end = strchr(name_start, ',');
        if (name_end != NULL) {
            strncpy(resume->name, name_start + 5, name_end - name_start - 5);
        }
    }

    // Extract the skills
    if (skills_start != NULL) {
        char* skills_end = strchr(skills_start, ',');
        if (skills_end != NULL) {
            strncpy(resume->skills, skills_start + 7, skills_end - skills_start - 7);
        }
    }

    // Extract the experience
    if (experience_start != NULL) {
        char* experience_end = strchr(experience_start, ',');
        if (experience_end != NULL) {
            resume->experience = atoi(experience_start + 10);
        }
    }
}

int main() {
    // Create a sample resume
    char* resume_text = "Name: John Doe\nSkills: C, C++, Java\nExperience: 5";

    // Create a resume structure to store the parsed data
    Resume resume;

    // Parse the resume
    parse_resume(resume_text, &resume);

    // Print the parsed data
    printf("Name: %s\n", resume.name);
    printf("Skills: %s\n", resume.skills);
    printf("Experience: %d\n", resume.experience);

    return 0;
}