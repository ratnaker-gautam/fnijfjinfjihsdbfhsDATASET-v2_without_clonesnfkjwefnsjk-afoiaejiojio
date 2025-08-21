//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a resume
#define MAX_RESUME_SIZE 1024

// Define the maximum number of skills
#define MAX_SKILLS 10

// Define the maximum number of experiences
#define MAX_EXPERIENCES 10

// Define the maximum number of educations
#define MAX_EDUCATIONS 10

// Define the maximum number of certifications
#define MAX_CERTIFICATIONS 10

// Define the maximum number of awards
#define MAX_AWARDS 10

// Define the maximum number of languages
#define MAX_LANGUAGES 10

// Define the maximum number of references
#define MAX_REFERENCES 10

// Define the structure of a resume
typedef struct resume {
    char name[100];
    char email[100];
    char phone[100];
    char address[100];
    char objective[100];
    char skills[MAX_SKILLS][100];
    char experiences[MAX_EXPERIENCES][100];
    char educations[MAX_EDUCATIONS][100];
    char certifications[MAX_CERTIFICATIONS][100];
    char awards[MAX_AWARDS][100];
    char languages[MAX_LANGUAGES][100];
    char references[MAX_REFERENCES][100];
} resume;

// Define the function to parse a resume
void parse_resume(char *filename, resume *r) {
    // Open the resume file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open resume file\n");
        return;
    }

    // Read the resume file into a buffer
    char *buffer = malloc(MAX_RESUME_SIZE);
    if (buffer == NULL) {
        printf("Error: could not allocate memory for resume buffer\n");
        return;
    }
    fread(buffer, MAX_RESUME_SIZE, 1, fp);

    // Close the resume file
    fclose(fp);

    // Parse the resume buffer
    char *line = strtok(buffer, "\n");
    while (line != NULL) {
        // Parse the line
        char *key = strtok(line, ":");
        char *value = strtok(NULL, "\n");

        // Set the corresponding field in the resume structure
        if (strcmp(key, "name") == 0) {
            strcpy(r->name, value);
        } else if (strcmp(key, "email") == 0) {
            strcpy(r->email, value);
        } else if (strcmp(key, "phone") == 0) {
            strcpy(r->phone, value);
        } else if (strcmp(key, "address") == 0) {
            strcpy(r->address, value);
        } else if (strcmp(key, "objective") == 0) {
            strcpy(r->objective, value);
        } else if (strcmp(key, "skills") == 0) {
            char *skill = strtok(value, ",");
            int i = 0;
            while (skill != NULL) {
                strcpy(r->skills[i], skill);
                i++;
                skill = strtok(NULL, ",");
            }
        } else if (strcmp(key, "experiences") == 0) {
            char *experience = strtok(value, ",");
            int i = 0;
            while (experience != NULL) {
                strcpy(r->experiences[i], experience);
                i++;
                experience = strtok(NULL, ",");
            }
        } else if (strcmp(key, "educations") == 0) {
            char *education = strtok(value, ",");
            int i = 0;
            while (education != NULL) {
                strcpy(r->educations[i], education);
                i++;
                education = strtok(NULL, ",");
            }
        } else if (strcmp(key, "certifications") == 0) {
            char *certification = strtok(value, ",");
            int i = 0;
            while (certification != NULL) {
                strcpy(r->certifications[i], certification);
                i++;
                certification = strtok(NULL, ",");
            }
        } else if (strcmp(key, "awards") == 0) {
            char *award = strtok(value, ",");
            int i = 0;
            while (award != NULL) {
                strcpy(r->awards[i], award);
                i++;
                award = strtok(NULL, ",");
            }
        } else if (strcmp(key, "languages") == 0) {
            char *language = strtok(value, ",");
            int i = 0;
            while (language != NULL) {
                strcpy(r->languages[i], language);
                i++;
                language = strtok(NULL, ",");
            }
        } else if (strcmp(key, "references") == 0) {
            char *reference = strtok(value, ",");
            int i = 0;
            while (reference != NULL) {
                strcpy(r->references[i], reference);
                i++;
                reference = strtok(NULL, ",");
            }
        }

        // Get the next line
        line = strtok(NULL, "\n");
    }

    // Free the resume buffer
    free(buffer);
}

// Define the function to print a resume
void print_resume(resume *r) {
    // Print the resume
    printf("Name: %s\n", r->name);
    printf("Email: %s\n", r->email);
    printf("Phone: %s\n", r->phone);
    printf("Address: %s\n", r->address);
    printf("Objective: %s\n", r->objective);
    printf("Skills: ");
    for (int i = 0; i < MAX_SKILLS; i++) {
        if (strlen(r->skills[i]) > 0) {
            printf("%s, ", r->skills[i]);
        }
    }
    printf("\nExperiences: ");
    for (int i = 0; i < MAX_EXPERIENCES; i++) {
        if (strlen(r->experiences[i]) > 0) {
            printf("%s, ", r->experiences[i]);
        }
    }
    printf("\nEducations: ");
    for (int i = 0; i < MAX_EDUCATIONS; i++) {
        if (strlen(r->educations[i]) > 0) {
            printf("%s, ", r->educations[i]);
        }
    }
    printf("\nCertifications: ");
    for (int i = 0; i < MAX_CERTIFICATIONS; i++) {
        if (strlen(r->certifications[i]) > 0) {
            printf("%s, ", r->certifications[i]);
        }
    }
    printf("\nAwards: ");
    for (int i = 0; i < MAX_AWARDS; i++) {
        if (strlen(r->awards[i]) > 0) {
            printf("%s, ", r->awards[i]);
        }
    }
    printf("\nLanguages: ");
    for (int i = 0; i < MAX_LANGUAGES; i++) {
        if (strlen(r->languages[i]) > 0) {
            printf("%s, ", r->languages[i]);
        }
    }
    printf("\nReferences: ");
    for (int i = 0; i < MAX_REFERENCES; i++) {
        if (strlen(r->references[i]) > 0) {
            printf("%s, ", r->references[i]);
        }
    }
}

// Define the main function
int main() {
    // Create a resume
    resume r;

    // Parse the resume from a file
    parse_resume("resume.txt", &r);

    // Print the resume
    print_resume(&r);

    return 0;
}