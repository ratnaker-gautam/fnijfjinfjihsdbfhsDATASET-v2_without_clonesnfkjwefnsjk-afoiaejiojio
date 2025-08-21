//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_SKILLS 10
#define MAX_RESUME_LENGTH 500

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_NAME_LENGTH];
    int skill_count;
} Resume;

// Function to initialize the resume
void initializeResume(Resume *resume) {
    memset(resume->name, 0, MAX_NAME_LENGTH);
    memset(resume->email, 0, MAX_EMAIL_LENGTH);
    memset(resume->phone, 0, MAX_PHONE_LENGTH);
    resume->skill_count = 0;
}

// Function to parse the resume from a text input
void parseResume(const char *input, Resume *resume) {
    char *line;
    char *temp_input = strdup(input);  // Duplicate the input string for tokenization
    line = strtok(temp_input, "\n");
    
    // Parse name
    if (line) {
        strncpy(resume->name, line, MAX_NAME_LENGTH);
    }
    
    // Parse email
    line = strtok(NULL, "\n");
    if (line) {
        strncpy(resume->email, line, MAX_EMAIL_LENGTH);
    }

    // Parse phone
    line = strtok(NULL, "\n");
    if (line) {
        strncpy(resume->phone, line, MAX_PHONE_LENGTH);
    }

    // Parse skills
    while (resume->skill_count < MAX_SKILLS && (line = strtok(NULL, "\n")) != NULL) {
        strncpy(resume->skills[resume->skill_count], line, MAX_NAME_LENGTH);
        resume->skill_count++;
    }
    
    free(temp_input);  // Free the duplicated string
}

// Function to display the parsed resume
void displayResume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
}

int main() {
    const char *input_resume = 
        "John Doe\n"
        "john.doe@example.com\n"
        "555-123-4567\n"
        "C Programming\n"
        "Data Structures\n"
        "Algorithms\n"
        "Web Development\n"
        "Machine Learning\n";

    Resume myResume;
    initializeResume(&myResume);
    parseResume(input_resume, &myResume);
    displayResume(&myResume);
    
    return 0;
}