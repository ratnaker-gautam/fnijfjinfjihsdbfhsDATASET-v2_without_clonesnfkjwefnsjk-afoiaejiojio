//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 100

// Structure to store a resume entry
typedef struct resume_entry {
    char *name;
    char *email;
    char *phone;
    char *address;
    char *skills;
    char *experience;
    char *education;
} resume_entry;

// Function to parse a resume file and store the data in a resume_entry struct
int parse_resume(char *filename, resume_entry *entry) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int line_num = 0;

    // Open the resume file
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening resume file");
        return -1;
    }

    // Read each line of the resume file
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        line_num++;

        // Parse the line and store the data in the resume_entry struct
        if (strncmp(line, "Name:", 5) == 0) {
            entry->name = strdup(line + 5);
        } else if (strncmp(line, "Email:", 6) == 0) {
            entry->email = strdup(line + 6);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            entry->phone = strdup(line + 6);
        } else if (strncmp(line, "Address:", 8) == 0) {
            entry->address = strdup(line + 8);
        } else if (strncmp(line, "Skills:", 7) == 0) {
            entry->skills = strdup(line + 7);
        } else if (strncmp(line, "Experience:", 10) == 0) {
            entry->experience = strdup(line + 10);
        } else if (strncmp(line, "Education:", 9) == 0) {
            entry->education = strdup(line + 9);
        }
    }

    // Close the resume file
    fclose(fp);

    return 0;
}

// Function to print the resume_entry struct
void print_resume(resume_entry *entry) {
    printf("Name: %s\n", entry->name);
    printf("Email: %s\n", entry->email);
    printf("Phone: %s\n", entry->phone);
    printf("Address: %s\n", entry->address);
    printf("Skills: %s\n", entry->skills);
    printf("Experience: %s\n", entry->experience);
    printf("Education: %s\n", entry->education);
}

// Main function
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s resume_file\n", argv[0]);
        return -1;
    }

    // Parse the resume file
    resume_entry entry;
    int result = parse_resume(argv[1], &entry);
    if (result != 0) {
        return -1;
    }

    // Print the resume
    print_resume(&entry);

    // Free the memory allocated for the resume_entry struct
    free(entry.name);
    free(entry.email);
    free(entry.phone);
    free(entry.address);
    free(entry.skills);
    free(entry.experience);
    free(entry.education);

    return 0;
}