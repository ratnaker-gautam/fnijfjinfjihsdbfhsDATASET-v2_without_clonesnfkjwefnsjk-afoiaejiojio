//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_RESUME_LENGTH 10000
#define MAX_FIELD_LENGTH 256
#define MAX_FIELDS 10

// Struct to store resume data
typedef struct {
    char name[MAX_FIELD_LENGTH];
    char email[MAX_FIELD_LENGTH];
    char phone[MAX_FIELD_LENGTH];
    char address[MAX_FIELD_LENGTH];
    char objective[MAX_FIELD_LENGTH];
    char education[MAX_FIELD_LENGTH];
    char experience[MAX_FIELD_LENGTH];
    char skills[MAX_FIELD_LENGTH];
    int num_fields;
} Resume;

// Function to parse a line of text and extract field data
void parse_line(char *line, int field_index, char *field_data) {
    char *token = strtok(line, ",");
    while (token!= NULL) {
        if (field_index == 0) {
            strcpy(field_data, token);
        }
        field_index++;
        token = strtok(NULL, ",");
    }
}

// Function to parse a resume and extract data
Resume parse_resume(char *resume_text) {
    Resume resume;
    resume.num_fields = 0;
    char *line = strtok(resume_text, "\n");
    while (line!= NULL) {
        char field_data[MAX_FIELD_LENGTH];
        int field_index = 0;
        parse_line(line, field_index, field_data);
        if (field_index == 0) {
            strcpy(resume.name, field_data);
        } else if (field_index == 1) {
            strcpy(resume.email, field_data);
        } else if (field_index == 2) {
            strcpy(resume.phone, field_data);
        } else if (field_index == 3) {
            strcpy(resume.address, field_data);
        } else if (field_index == 4) {
            strcpy(resume.objective, field_data);
        } else if (field_index == 5) {
            strcpy(resume.education, field_data);
        } else if (field_index == 6) {
            strcpy(resume.experience, field_data);
        } else if (field_index == 7) {
            strcpy(resume.skills, field_data);
        }
        resume.num_fields++;
        line = strtok(NULL, "\n");
    }
    return resume;
}

// Function to print resume data
void print_resume(Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Objective: %s\n", resume.objective);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);
    printf("Skills: %s\n", resume.skills);
    printf("Number of fields: %d\n", resume.num_fields);
}

// Main function
int main() {
    char resume_text[MAX_RESUME_LENGTH];
    printf("Enter resume text:\n");
    fgets(resume_text, MAX_RESUME_LENGTH, stdin);
    Resume resume = parse_resume(resume_text);
    print_resume(resume);
    return 0;
}