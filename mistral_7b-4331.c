//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the resume struct
typedef struct {
    char name[50];
    char position[50];
    char company[50];
    int years_of_experience;
} resume_t;

int main() {
    FILE *resume_file; // Declare file pointer
    char line[1024]; // Declare line buffer
    resume_t *resume; // Declare resume pointer
    int line_number = 0; // Initialize line counter

    // Open the resume file
    resume_file = fopen("resume.txt", "r");

    // Check if file is open, if not, print error message and exit
    if (resume_file == NULL) {
        printf("Error opening resume file.\n");
        return 1;
    }

    // Allocate memory for the resume struct
    resume = (resume_t *) malloc(sizeof(resume_t));

    // Process each line in the resume file
    while (fgets(line, sizeof(line), resume_file)) {
        line_number++; // Increment line counter

        // Use a series of if statements to determine which section of the resume is being parsed
        if (strstr(line, "Name:") != NULL) {
            strcpy(resume->name, line + 6); // Extract name from line
        }

        if (strstr(line, "Position:") != NULL) {
            strcpy(resume->position, line + 8); // Extract position from line
        }

        if (strstr(line, "Company:") != NULL) {
            strcpy(resume->company, line + 7); // Extract company from line
        }

        if (strstr(line, "Years of Experience:") != NULL) {
            sscanf(line, "Years of Experience: %d", &resume->years_of_experience); // Extract years of experience using sscanf
            break; // Exit the loop once all information has been extracted
        }
    }

    // Print the parsed resume information
    printf("Name: %s\n", resume->name);
    printf("Position: %s\n", resume->position);
    printf("Company: %s\n", resume->company);
    printf("Years of Experience: %d\n", resume->years_of_experience);

    // Free memory allocated for the resume struct
    free(resume);

    // Close the resume file
    fclose(resume_file);

    // Alan Turing-style commentary
    printf("\nEnigma, my dear Colossus,\n");
    printf("I have deciphered the resume's cryptic lines,\n");
    printf("Extracted the Name, Position, Company, and Experience,\n");
    printf("A testament to your decoding prowess, you see.\n");

    return 0;
}