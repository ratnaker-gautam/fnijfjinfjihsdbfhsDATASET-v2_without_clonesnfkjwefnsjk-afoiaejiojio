//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 255
#define MAX_PHONE_LENGTH 20
#define MAX_SKILLS_LENGTH 500
#define MAX_EXPERIENCE_LENGTH 500

// Struct to hold parsed resume data
typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
} Resume;

// Function to parse a single line from the resume
void parse_line(const char *line, Resume *resume) {
    if (strstr(line, "Name:")) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:")) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:")) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Skills:")) {
        sscanf(line, "Skills: %[^\n]", resume->skills);
    } else if (strstr(line, "Experience:")) {
        sscanf(line, "Experience: %[^\n]", resume->experience);
    }
}

// Function to read and parse the resume file
void parse_resume_file(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_line(line, resume);
    }

    fclose(file);
}

// Function to display the parsed resume data
void display_resume(const Resume *resume) {
    printf("Parsed Resume Information:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
}

// Function to validate email format
int is_valid_email(const char *email) {
    const char *at = strchr(email, '@');
    return (at && strstr(at, "."));
}

// Function to validate phone format
int is_valid_phone(const char *phone) {
    return strlen(phone) >= 7 && strlen(phone) <= 15;
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    Resume resume;
    memset(&resume, 0, sizeof(resume));

    parse_resume_file(argv[1], &resume);

    if (!is_valid_email(resume.email)) {
        fprintf(stderr, "Error: Invalid email format!\n");
        exit(EXIT_FAILURE);
    }

    if (!is_valid_phone(resume.phone)) {
        fprintf(stderr, "Error: Invalid phone format!\n");
        exit(EXIT_FAILURE);
    }

    display_resume(&resume);

    return EXIT_SUCCESS;
}