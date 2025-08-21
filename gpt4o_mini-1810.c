//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_NAME_LENGTH 50
#define MAX_SKILLS 5
#define MAX_LANGUAGES 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char skills[MAX_SKILLS][MAX_NAME_LENGTH];
    char languages[MAX_LANGUAGES][MAX_NAME_LENGTH];
} Resume;

void printResume(Resume *resume) {
    printf("\n--- Here comes the superstar ---\n");
    printf("Name: %s\n", resume->name);
    printf("Age: %d\n", resume->age);
    printf("Skills:\n");
    for (int i = 0; i < MAX_SKILLS; i++) {
        if (strlen(resume->skills[i]) > 0)
            printf("- %s\n", resume->skills[i]);
    }
    printf("Languages known:\n");
    for (int i = 0; i < MAX_LANGUAGES; i++) {
        if (strlen(resume->languages[i]) > 0)
            printf("- %s\n", resume->languages[i]);
    }
    printf("--- End of the superstar ---\n\n");
}

void parseResume(char *inputLine, Resume *resume) {
    char *token = strtok(inputLine, ",");
    
    if (token != NULL) { 
        strncpy(resume->name, token, MAX_NAME_LENGTH);
        token = strtok(NULL, ",");
    }
    
    if (token != NULL) {
        resume->age = atoi(token);
        token = strtok(NULL, ",");
    }

    int skillCount = 0;
    while (token != NULL && skillCount < MAX_SKILLS) {
        strncpy(resume->skills[skillCount++], token, MAX_NAME_LENGTH);
        token = strtok(NULL, ",");
    }

    int langCount = 0;
    while (token != NULL && langCount < MAX_LANGUAGES) {
        strncpy(resume->languages[langCount++], token, MAX_NAME_LENGTH);
        token = strtok(NULL, ",");
    }
}

int main() {
    Resume resumes[MAX_RESUMES];
    int resumeCounter = 0;
    
    char inputBuffer[256];
    
    printf("Welcome to the Resume Parsing Fiesta!\n");
    printf("Please enter resumes in the following format:\n");
    printf("Name,Age,Skill1,Skill2,...,SkillN,Language1,Language2,...,LanguageM\n");
    printf("Type 'exit' when you are done.\n\n");

    while (resumeCounter < MAX_RESUMES) {
        printf("Enter resume #%d: ", resumeCounter + 1);
        fgets(inputBuffer, sizeof(inputBuffer), stdin);
        
        if (strncmp(inputBuffer, "exit", 4) == 0) {
            break;
        }
        
        inputBuffer[strcspn(inputBuffer, "\n")] = 0; // Remove newline character

        Resume newResume;
        parseResume(inputBuffer, &newResume);
        
        if (strlen(newResume.name) == 0) {
            printf("Oops! This resume seems to have vanished! Try again!\n");
            continue; // Skip empty resumes
        }

        resumes[resumeCounter++] = newResume;
        printf("Got it! Resume added with flair! 🎉\n");
    }

    printf("\nHere are all the resumes we gathered:\n");
    
    for (int i = 0; i < resumeCounter; i++) {
        printResume(&resumes[i]);
    }

    printf("Thanks for the madness! We're off to save the world one resume at a time! 🚀\n");
    return 0;
}