//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of a resume
#define MAX_RESUME_LENGTH 10000

// Define the maximum number of skills to store
#define MAX_SKILLS 50

// Define the maximum number of experiences to store
#define MAX_EXPERIENCES 50

// Define the maximum length of a skill or experience
#define MAX_SKILL_OR_EXPERIENCE_LENGTH 50

// Define the data structure to store a resume
typedef struct resume {
    char name[50];
    char email[50];
    char phone[20];
    char address[100];
    char summary[MAX_RESUME_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_OR_EXPERIENCE_LENGTH];
    int num_skills;
    char experiences[MAX_EXPERIENCES][MAX_SKILL_OR_EXPERIENCE_LENGTH];
    int num_experiences;
} resume;

// Define the function to parse a resume
int parse_resume(const char *filename, resume *resume) {
    // Open the resume file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }

    // Read the resume into a string
    char *resume_text = malloc(MAX_RESUME_LENGTH);
    if (resume_text == NULL) {
        fclose(file);
        return -1;
    }
    fread(resume_text, MAX_RESUME_LENGTH, 1, file);
    fclose(file);

    // Tokenize the resume into individual words
    char *tokens[MAX_RESUME_LENGTH];
    int num_tokens = 0;
    char *token = strtok(resume_text, " ");
    while (token != NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }

    // Extract the name from the resume
    int i = 0;
    while (i < num_tokens && strcmp(tokens[i], "Name:") != 0) {
        i++;
    }
    if (i < num_tokens) {
        i++;
        strcpy(resume->name, tokens[i]);
    }

    // Extract the email from the resume
    i = 0;
    while (i < num_tokens && strcmp(tokens[i], "Email:") != 0) {
        i++;
    }
    if (i < num_tokens) {
        i++;
        strcpy(resume->email, tokens[i]);
    }

    // Extract the phone number from the resume
    i = 0;
    while (i < num_tokens && strcmp(tokens[i], "Phone:") != 0) {
        i++;
    }
    if (i < num_tokens) {
        i++;
        strcpy(resume->phone, tokens[i]);
    }

    // Extract the address from the resume
    i = 0;
    while (i < num_tokens && strcmp(tokens[i], "Address:") != 0) {
        i++;
    }
    if (i < num_tokens) {
        i++;
        strcpy(resume->address, tokens[i]);
    }

    // Extract the summary from the resume
    i = 0;
    while (i < num_tokens && strcmp(tokens[i], "Summary:") != 0) {
        i++;
    }
    if (i < num_tokens) {
        i++;
        strcpy(resume->summary, tokens[i]);
    }

    // Extract the skills from the resume
    i = 0;
    resume->num_skills = 0;
    while (i < num_tokens && strcmp(tokens[i], "Skills:") != 0) {
        i++;
    }
    if (i < num_tokens) {
        i++;
        while (i < num_tokens && strcmp(tokens[i], "Experience:") != 0) {
            strcpy(resume->skills[resume->num_skills++], tokens[i++]);
        }
    }

    // Extract the experiences from the resume
    i = 0;
    resume->num_experiences = 0;
    while (i < num_tokens && strcmp(tokens[i], "Experience:") != 0) {
        i++;
    }
    if (i < num_tokens) {
        i++;
        while (i < num_tokens) {
            strcpy(resume->experiences[resume->num_experiences++], tokens[i++]);
        }
    }

    // Free the memory allocated for the resume text
    free(resume_text);

    // Return 0 if the resume was parsed successfully
    return 0;
}

// Define the function to print a resume
void print_resume(const resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Summary: %s\n", resume->summary);
    printf("Skills: ");
    for (int i = 0; i < resume->num_skills; i++) {
        printf("%s, ", resume->skills[i]);
    }
    printf("\n");
    printf("Experiences: ");
    for (int i = 0; i < resume->num_experiences; i++) {
        printf("%s, ", resume->experiences[i]);
    }
    printf("\n");
}

// Define the main function
int main() {
    // Create a resume object
    resume resume;

    // Parse the resume file
    int result = parse_resume("resume.txt", &resume);
    if (result != 0) {
        printf("Error parsing resume\n");
        return 1;
    }

    // Print the resume
    print_resume(&resume);

    return 0;
}