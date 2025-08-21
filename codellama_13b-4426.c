//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: single-threaded
/*
 * A unique C Resume Parsing System example program in a single-threaded style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_SKILLS_LENGTH 100
#define MAX_EXPERIENCE_LENGTH 50

// Define the structure for a resume
typedef struct {
    char name[MAX_NAME_LENGTH];
    char skills[MAX_SKILLS_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
} Resume;

// Define the function to parse the resume
void parseResume(char* resumeText, Resume* resume) {
    // Initialize the resume structure
    resume->name[0] = '\0';
    resume->skills[0] = '\0';
    resume->experience[0] = '\0';

    // Split the resume text into an array of words
    char* words[100];
    int wordCount = 0;
    char* token = strtok(resumeText, " ");
    while (token != NULL) {
        words[wordCount++] = token;
        token = strtok(NULL, " ");
    }

    // Parse the name
    int nameIndex = -1;
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(words[i], "Name:") == 0) {
            nameIndex = i + 1;
            break;
        }
    }
    if (nameIndex != -1) {
        strcpy(resume->name, words[nameIndex]);
    }

    // Parse the skills
    int skillsIndex = -1;
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(words[i], "Skills:") == 0) {
            skillsIndex = i + 1;
            break;
        }
    }
    if (skillsIndex != -1) {
        strcpy(resume->skills, words[skillsIndex]);
    }

    // Parse the experience
    int experienceIndex = -1;
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(words[i], "Experience:") == 0) {
            experienceIndex = i + 1;
            break;
        }
    }
    if (experienceIndex != -1) {
        strcpy(resume->experience, words[experienceIndex]);
    }
}

int main() {
    // Create a resume structure
    Resume resume;

    // Parse the resume text
    char resumeText[] = "Name: John Doe Skills: C, Java, Python Experience: 5 years";
    parseResume(resumeText, &resume);

    // Print the parsed information
    printf("Name: %s\n", resume.name);
    printf("Skills: %s\n", resume.skills);
    printf("Experience: %s\n", resume.experience);

    return 0;
}