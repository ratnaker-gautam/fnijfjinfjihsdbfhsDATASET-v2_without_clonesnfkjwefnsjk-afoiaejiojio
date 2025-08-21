//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: peaceful
// Resume Parsing System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NAME_LENGTH 64
#define MAX_SKILL_LENGTH 32

// Structure to store the parsed data
typedef struct {
    char name[MAX_NAME_LENGTH];
    char skill[MAX_SKILL_LENGTH];
    int experience;
    int salary;
} Resume;

// Function to parse the resume data from a file
Resume* parse_resume(char* file_path) {
    // Open the file and check for errors
    FILE* file = fopen(file_path, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", file_path);
        return NULL;
    }

    // Allocate memory for the resume structure
    Resume* resume = malloc(sizeof(Resume));
    if (resume == NULL) {
        printf("Error allocating memory for resume structure\n");
        fclose(file);
        return NULL;
    }

    // Read the file line by line and parse the data
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        // Check if the line is a name line
        if (strstr(line, "Name:") != NULL) {
            // Extract the name from the line
            char* name = strtok(line, ":");
            if (name != NULL) {
                strncpy(resume->name, name, MAX_NAME_LENGTH);
            }
        }
        // Check if the line is a skill line
        else if (strstr(line, "Skill:") != NULL) {
            // Extract the skill from the line
            char* skill = strtok(line, ":");
            if (skill != NULL) {
                strncpy(resume->skill, skill, MAX_SKILL_LENGTH);
            }
        }
        // Check if the line is an experience line
        else if (strstr(line, "Experience:") != NULL) {
            // Extract the experience from the line
            char* experience = strtok(line, ":");
            if (experience != NULL) {
                resume->experience = atoi(experience);
            }
        }
        // Check if the line is a salary line
        else if (strstr(line, "Salary:") != NULL) {
            // Extract the salary from the line
            char* salary = strtok(line, ":");
            if (salary != NULL) {
                resume->salary = atoi(salary);
            }
        }
    }

    // Close the file and return the resume structure
    fclose(file);
    return resume;
}

// Function to print the parsed resume data
void print_resume(Resume* resume) {
    printf("Name: %s\n", resume->name);
    printf("Skill: %s\n", resume->skill);
    printf("Experience: %d\n", resume->experience);
    printf("Salary: %d\n", resume->salary);
}

int main(void) {
    // Parse the resume data from a file
    Resume* resume = parse_resume("resume.txt");
    if (resume == NULL) {
        printf("Error parsing resume data\n");
        return 1;
    }

    // Print the parsed resume data
    print_resume(resume);

    // Free the memory allocated for the resume structure
    free(resume);
    return 0;
}