//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: satisfied
/*
 * C Resume Parsing System
 *
 * This program takes a resume as input and parses it to extract information.
 * It uses a simple state machine to parse the resume and extract relevant information.
 */

#include <stdio.h>
#include <string.h>

// Define the states in the state machine
enum states {
    START,
    NAME,
    EDUCATION,
    EXPERIENCE,
    SKILLS,
    END
};

// Define the structure to hold the parsed information
struct parsed_resume {
    char *name;
    char *education;
    char *experience;
    char *skills;
};

// Define the function to parse the resume
struct parsed_resume parse_resume(char *resume) {
    struct parsed_resume parsed;
    enum states state = START;
    char *token;
    char *delimiter = " ";

    // Initialize the parsed information
    parsed.name = NULL;
    parsed.education = NULL;
    parsed.experience = NULL;
    parsed.skills = NULL;

    // Iterate through each token in the resume
    token = strtok(resume, delimiter);
    while (token != NULL) {
        // Check the current state and update the parsed information accordingly
        switch (state) {
            case START:
                if (strcmp(token, "Name:") == 0) {
                    state = NAME;
                } else if (strcmp(token, "Education:") == 0) {
                    state = EDUCATION;
                } else if (strcmp(token, "Experience:") == 0) {
                    state = EXPERIENCE;
                } else if (strcmp(token, "Skills:") == 0) {
                    state = SKILLS;
                }
                break;
            case NAME:
                parsed.name = token;
                state = START;
                break;
            case EDUCATION:
                parsed.education = token;
                state = START;
                break;
            case EXPERIENCE:
                parsed.experience = token;
                state = START;
                break;
            case SKILLS:
                parsed.skills = token;
                state = START;
                break;
            default:
                break;
        }

        // Get the next token
        token = strtok(NULL, delimiter);
    }

    return parsed;
}

// Define the main function
int main() {
    // Read the resume from the user
    char resume[1024];
    printf("Enter the resume: ");
    fgets(resume, sizeof(resume), stdin);

    // Parse the resume
    struct parsed_resume parsed = parse_resume(resume);

    // Print the parsed information
    printf("Name: %s\n", parsed.name);
    printf("Education: %s\n", parsed.education);
    printf("Experience: %s\n", parsed.experience);
    printf("Skills: %s\n", parsed.skills);

    return 0;
}