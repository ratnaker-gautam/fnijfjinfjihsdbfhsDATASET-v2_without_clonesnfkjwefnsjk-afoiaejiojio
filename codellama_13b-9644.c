//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: portable
/*
 * resume_parser.c
 *
 * A unique C Resume Parsing System example program in a portable style.
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 256

typedef struct {
    char name[MAX_FIELD_LENGTH];
    char email[MAX_FIELD_LENGTH];
    char phone[MAX_FIELD_LENGTH];
    char address[MAX_FIELD_LENGTH];
    char education[MAX_FIELD_LENGTH];
    char experience[MAX_FIELD_LENGTH];
    char skills[MAX_FIELD_LENGTH];
} ResumeData;

int main(int argc, char *argv[]) {
    ResumeData data;
    char line[MAX_LINE_LENGTH];
    char *field, *value;

    // Initialize the resume data
    memset(&data, 0, sizeof(data));

    // Open the resume file
    FILE *file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read the resume file line by line
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        // Check if the line is a field
        if (strncmp(line, "Name: ", 6) == 0) {
            field = "Name";
            value = line + 6;
        } else if (strncmp(line, "Email: ", 7) == 0) {
            field = "Email";
            value = line + 7;
        } else if (strncmp(line, "Phone: ", 7) == 0) {
            field = "Phone";
            value = line + 7;
        } else if (strncmp(line, "Address: ", 9) == 0) {
            field = "Address";
            value = line + 9;
        } else if (strncmp(line, "Education: ", 11) == 0) {
            field = "Education";
            value = line + 11;
        } else if (strncmp(line, "Experience: ", 12) == 0) {
            field = "Experience";
            value = line + 12;
        } else if (strncmp(line, "Skills: ", 8) == 0) {
            field = "Skills";
            value = line + 8;
        } else {
            // Ignore other lines
            continue;
        }

        // Copy the value to the resume data
        if (strcmp(field, "Name") == 0) {
            strcpy(data.name, value);
        } else if (strcmp(field, "Email") == 0) {
            strcpy(data.email, value);
        } else if (strcmp(field, "Phone") == 0) {
            strcpy(data.phone, value);
        } else if (strcmp(field, "Address") == 0) {
            strcpy(data.address, value);
        } else if (strcmp(field, "Education") == 0) {
            strcpy(data.education, value);
        } else if (strcmp(field, "Experience") == 0) {
            strcpy(data.experience, value);
        } else if (strcmp(field, "Skills") == 0) {
            strcpy(data.skills, value);
        }
    }

    // Close the file
    fclose(file);

    // Print the resume data
    printf("Name: %s\n", data.name);
    printf("Email: %s\n", data.email);
    printf("Phone: %s\n", data.phone);
    printf("Address: %s\n", data.address);
    printf("Education: %s\n", data.education);
    printf("Experience: %s\n", data.experience);
    printf("Skills: %s\n", data.skills);

    return 0;
}