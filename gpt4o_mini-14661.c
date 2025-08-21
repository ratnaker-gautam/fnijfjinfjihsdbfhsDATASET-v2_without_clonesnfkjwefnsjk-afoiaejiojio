//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LENGTH 256

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char phone[MAX_LENGTH];
    char skills[MAX_LENGTH];
    char experience[MAX_LENGTH];
} Resume;

// Function to parse the resume from a given file
void parseResume(const char* filename, Resume* resume) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Hey there! Did you lose this file: %s?\n", filename);
        exit(EXIT_FAILURE);
    }

    fgets(resume->name, MAX_LENGTH, file);
    fgets(resume->email, MAX_LENGTH, file);
    fgets(resume->phone, MAX_LENGTH, file);
    fgets(resume->skills, MAX_LENGTH, file);
    fgets(resume->experience, MAX_LENGTH, file);

    fclose(file);
}

// Function to print the resume details
void printResume(const Resume* resume) {
    printf("----- Resume Details -----\n");
    printf("Name: %s", resume->name);
    printf("Email: %s", resume->email);
    printf("Phone: %s", resume->phone);
    printf("Skills: %s", resume->skills);
    printf("Experience: %s", resume->experience);
    printf("-------------------------\n");
}

// Function to show a random motivational note
void motivationalNote() {
    const char* messages[] = {
        "Keep calm and code on!",
        "Believe in your resume, just like your mom does!",
        "If at first you don’t succeed – call it version 1.0!",
        "Remember, a resume is just a piece of paper - unless it has pizza on it!",
        "In a world full of code, be the bug that makes a difference!"
    };
    int index = rand() % 5;
    printf("%s\n", messages[index]);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Oh no! You forgot to give me a resume. Usage: %s <resume_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;

    // Parsing the resume given as a command line argument
    parseResume(argv[1], &resumes[resumeCount]);
    
    // Update resume count
    resumeCount++;

    // Printing the parsed resume
    for (int i = 0; i < resumeCount; i++) {
        printResume(&resumes[i]);
    }

    // Show motivational note
    motivationalNote();
    
    printf("There you go! Resume parsed, future employee!\n");
    return 0;
}