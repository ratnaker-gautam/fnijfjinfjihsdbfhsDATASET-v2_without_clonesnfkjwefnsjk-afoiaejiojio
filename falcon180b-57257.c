//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 50
#define MAX_EDUCATION_LENGTH 100
#define MAX_EXPERIENCE_LENGTH 100

// Define the structure of the resume
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    char education[MAX_EDUCATION_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
} Resume;

// Function to parse the name field
void parseName(char* input, Resume* resume) {
    strncpy(resume->name, input, MAX_NAME_LENGTH);
    resume->name[MAX_NAME_LENGTH - 1] = '\0';
}

// Function to parse the age field
void parseAge(char* input, Resume* resume) {
    resume->age = atoi(input);
}

// Function to parse the education field
void parseEducation(char* input, Resume* resume) {
    strncpy(resume->education, input, MAX_EDUCATION_LENGTH);
    resume->education[MAX_EDUCATION_LENGTH - 1] = '\0';
}

// Function to parse the experience field
void parseExperience(char* input, Resume* resume) {
    strncpy(resume->experience, input, MAX_EXPERIENCE_LENGTH);
    resume->experience[MAX_EXPERIENCE_LENGTH - 1] = '\0';
}

// Function to print the resume
void printResume(Resume* resume) {
    printf("Name: %s\n", resume->name);
    printf("Age: %d\n", resume->age);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
}

int main() {
    // Define the input resume
    char inputResume[] = "John Doe, 25, BS in Computer Science, 2 years of experience in C programming";

    // Initialize the resume structure
    Resume resume;

    // Parse the name field
    char* name = strtok(inputResume, ", ");
    parseName(name, &resume);

    // Parse the age field
    name = strtok(NULL, ", ");
    parseAge(name, &resume);

    // Parse the education field
    name = strtok(NULL, ", ");
    parseEducation(name, &resume);

    // Parse the experience field
    name = strtok(NULL, ", ");
    parseExperience(name, &resume);

    // Print the parsed resume
    printResume(&resume);

    return 0;
}