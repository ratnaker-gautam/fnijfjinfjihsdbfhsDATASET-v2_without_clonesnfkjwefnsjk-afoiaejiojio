//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: light-weight
#include <stdio.h>
#include <string.h>

#define MAX_RESUME_LENGTH 1000
#define MAX_RESUME_FIELDS 10

typedef struct {
    char name[50];
    char email[50];
    char phone[50];
    char address[50];
    char education[50];
    char experience[50];
    char skills[50];
    char achievements[50];
    char projects[50];
    char references[50];
} Resume;

void parse_resume(char *resume_text, Resume *resume) {
    char *name = strtok(resume_text, ",");
    strcpy(resume->name, name);

    char *email = strtok(NULL, ",");
    strcpy(resume->email, email);

    char *phone = strtok(NULL, ",");
    strcpy(resume->phone, phone);

    char *address = strtok(NULL, ",");
    strcpy(resume->address, address);

    char *education = strtok(NULL, ",");
    strcpy(resume->education, education);

    char *experience = strtok(NULL, ",");
    strcpy(resume->experience, experience);

    char *skills = strtok(NULL, ",");
    strcpy(resume->skills, skills);

    char *achievements = strtok(NULL, ",");
    strcpy(resume->achievements, achievements);

    char *projects = strtok(NULL, ",");
    strcpy(resume->projects, projects);

    char *references = strtok(NULL, ",");
    strcpy(resume->references, references);
}

int main() {
    char resume_text[MAX_RESUME_LENGTH] = "John Doe, johndoe@example.com, 123-456-7890, 123 Main St, B.S. Computer Science, 2 years, C, C++, Java, 5, Project 1, Project 2, Reference 1";
    Resume resume;
    parse_resume(resume_text, &resume);
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);
    printf("Skills: %s\n", resume.skills);
    printf("Achievements: %s\n", resume.achievements);
    printf("Projects: %s\n", resume.projects);
    printf("References: %s\n", resume.references);
    return 0;
}