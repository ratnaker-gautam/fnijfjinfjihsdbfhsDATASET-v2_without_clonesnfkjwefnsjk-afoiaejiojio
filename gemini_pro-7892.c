//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Wow! A resume parsing system? In C?
// Let's dive into the world of resume parsing and see what surprises await us!

// Our trusty resume database
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *skills[10];  // Let's assume a maximum of 10 skills
    int num_skills;
} resume;

// Function to parse a line of text and extract the name, email, and phone number
void parse_personal_info(char *line, resume *r) {
    // We'll use strtok() to split the line on whitespace
    char *token = strtok(line, " ");

    // Check if we have a name
    if (token != NULL) {
        r->name = strdup(token);
    }

    // Check if we have an email
    token = strtok(NULL, " ");
    if (token != NULL) {
        r->email = strdup(token);
    }

    // Check if we have a phone number
    token = strtok(NULL, " ");
    if (token != NULL) {
        r->phone = strdup(token);
    }
}

// Function to parse a line of text and extract the skills
void parse_skills(char *line, resume *r) {
    // We'll use strtok() to split the line on commas
    char *token = strtok(line, ",");

    // Initialize the number of skills
    r->num_skills = 0;

    // Loop through the tokens and add them to the skills array
    while (token != NULL) {
        // Trim any whitespace from the token
        while (isspace(*token)) {
            token++;
        }

        // Check if the token is empty
        if (*token == '\0') {
            break;
        }

        // Add the token to the skills array
        r->skills[r->num_skills] = strdup(token);
        r->num_skills++;

        // Move on to the next token
        token = strtok(NULL, ",");
    }
}

// Function to print a resume
void print_resume(resume *r) {
    // Print the personal information
    printf("Name: %s\n", r->name);
    printf("Email: %s\n", r->email);
    printf("Phone: %s\n", r->phone);

    // Print the skills
    printf("Skills:\n");
    for (int i = 0; i < r->num_skills; i++) {
        printf("  - %s\n", r->skills[i]);
    }
}

// Main function
int main() {
    // Let's create a resume object
    resume r;

    // Let's parse some sample data
    char line1[] = "John Doe johndoe@example.com 555-123-4567";
    char line2[] = "Skills: C, C++, Java, Python, JavaScript";

    // Parse the personal information
    parse_personal_info(line1, &r);

    // Parse the skills
    parse_skills(line2, &r);

    // Print the resume
    print_resume(&r);

    // Did you know that C is still a popular language for resume parsing? Who would've guessed!
}