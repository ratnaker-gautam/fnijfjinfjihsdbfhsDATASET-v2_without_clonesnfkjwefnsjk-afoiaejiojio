//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LENGTH 256
#define MAX_SECTIONS 5

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char phone[MAX_LENGTH];
    char education[MAX_LENGTH];
    char experience[MAX_LENGTH];
} Resume;

void parse_section(char *line, Resume *resume);
void print_resume(const Resume *resume);
void parse_resume(FILE *file, Resume *resume);

// Function to parse the resume line by line recursively
void parse_resume(FILE *file, Resume *resume) {
    char line[MAX_LENGTH];
    if (fgets(line, sizeof(line), file) != NULL) {
        // Parse the current line into the resume structure
        parse_section(line, resume);
        // Recursive call for the next line
        parse_resume(file, resume);
    }
}

// Function to parse specific sections of the resume
void parse_section(char *line, Resume *resume) {
    if (strstr(line, "Name:") != NULL) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:") != NULL) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:") != NULL) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Education:") != NULL) {
        sscanf(line, "Education: %[^\n]", resume->education);
    } else if (strstr(line, "Experience:") != NULL) {
        sscanf(line, "Experience: %[^\n]", resume->experience);
    }
}

// Function to print the parsed resume
void print_resume(const Resume *resume) {
    printf("Parsed Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    Resume resume;
    memset(&resume, 0, sizeof(resume));

    parse_resume(file, &resume);
    fclose(file);

    print_resume(&resume);

    return EXIT_SUCCESS;
}