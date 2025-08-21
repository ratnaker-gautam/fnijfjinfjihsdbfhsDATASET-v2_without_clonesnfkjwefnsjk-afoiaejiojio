//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to parse the resume
void parseResume(char* resume) {
    char* currentWord = strtok(resume, " "); // Tokenize the resume into individual words
    while (currentWord!= NULL) {
        if (strncmp(currentWord, "Experience", 8) == 0) {
            printf("Experience Section:\n");
            currentWord = strtok(NULL, " "); // Move to the next word after the "Experience" keyword
            while (currentWord!= NULL) {
                printf("%s\n", currentWord); // Print the experience word
                currentWord = strtok(NULL, " "); // Move to the next word
            }
        }
        else if (strncmp(currentWord, "Education", 8) == 0) {
            printf("Education Section:\n");
            currentWord = strtok(NULL, " "); // Move to the next word after the "Education" keyword
            while (currentWord!= NULL) {
                printf("%s\n", currentWord); // Print the education word
                currentWord = strtok(NULL, " "); // Move to the next word
            }
        }
        else if (strncmp(currentWord, "Skills", 6) == 0) {
            printf("Skills Section:\n");
            currentWord = strtok(NULL, " "); // Move to the next word after the "Skills" keyword
            while (currentWord!= NULL) {
                printf("%s\n", currentWord); // Print the skill word
                currentWord = strtok(NULL, " "); // Move to the next word
            }
        }
        else if (strncmp(currentWord, "References", 9) == 0) {
            printf("References Section:\n");
            currentWord = strtok(NULL, " "); // Move to the next word after the "References" keyword
            while (currentWord!= NULL) {
                printf("%s\n", currentWord); // Print the reference word
                currentWord = strtok(NULL, " "); // Move to the next word
            }
        }
        else if (strncmp(currentWord, "Certifications", 10) == 0) {
            printf("Certifications Section:\n");
            currentWord = strtok(NULL, " "); // Move to the next word after the "Certifications" keyword
            while (currentWord!= NULL) {
                printf("%s\n", currentWord); // Print the certification word
                currentWord = strtok(NULL, " "); // Move to the next word
            }
        }
        else if (strncmp(currentWord, "Projects", 7) == 0) {
            printf("Projects Section:\n");
            currentWord = strtok(NULL, " "); // Move to the next word after the "Projects" keyword
            while (currentWord!= NULL) {
                printf("%s\n", currentWord); // Print the project word
                currentWord = strtok(NULL, " "); // Move to the next word
            }
        }
        else {
            printf("%s\n", currentWord); // Print any other word
        }
        currentWord = strtok(NULL, " "); // Move to the next word
    }
}

int main() {
    char resume[1000]; // Buffer to hold the resume string
    printf("Enter your resume:\n");
    fgets(resume, sizeof(resume), stdin); // Read the resume from the user
    resume[strcspn(resume, "\n")] = '\0'; // Remove any trailing newline characters
    parseResume(resume); // Parse the resume
    return 0;
}