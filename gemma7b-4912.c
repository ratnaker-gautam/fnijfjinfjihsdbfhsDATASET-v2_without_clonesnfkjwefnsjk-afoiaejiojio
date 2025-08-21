//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

void parse_resume(char *resume) {
    char *name = NULL;
    char *position = NULL;
    char *company = NULL;
    char *summary = NULL;

    // Allocate memory for the parsed data
    name = malloc(256);
    position = malloc(256);
    company = malloc(256);
    summary = malloc(256);

    // Search for the name, position, company, and summary sections
    char *section = strstr(resume, "Name:");
    if (section) {
        section += 5; // Skip "Name:" and extra spaces
        strcpy(name, section);
    }

    section = strstr(resume, "Position:");
    if (section) {
        section += 9; // Skip "Position:" and extra spaces
        strcpy(position, section);
    }

    section = strstr(resume, "Company:");
    if (section) {
        section += 8; // Skip "Company:" and extra spaces
        strcpy(company, section);
    }

    section = strstr(resume, "Summary:");
    if (section) {
        section += 8; // Skip "Summary:" and extra spaces
        strcpy(summary, section);
    }

    // Print the parsed data
    printf("Name: %s\n", name);
    printf("Position: %s\n", position);
    printf("Company: %s\n", company);
    printf("Summary: %s\n", summary);

    // Free the allocated memory
    free(name);
    free(position);
    free(company);
    free(summary);
}

int main() {
    char *resume = "Jane Doe\nPosition: Software Engineer\nCompany: Google Inc.\nSummary: Highly motivated software engineer with a strong background in Java and Python. Expertise in software design, development, and testing.";

    parse_resume(resume);

    return 0;
}