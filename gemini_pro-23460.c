//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Serenity Resume Parsing System (SRPS)
// For a more peaceful and harmonious recruiting process

// Resume data structure
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *skills[10];
    int years_of_experience;
} resume_t;

// Parse a resume file into a resume data structure
resume_t *parse_resume(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }

    // Read the resume data
    resume_t *resume = malloc(sizeof(resume_t));
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Parse the name
        if (strncmp(line, "Name:", 5) == 0) {
            char *name = strdup(line + 5);
            resume->name = name;
        }
        // Parse the email
        else if (strncmp(line, "Email:", 6) == 0) {
            char *email = strdup(line + 6);
            resume->email = email;
        }
        // Parse the phone
        else if (strncmp(line, "Phone:", 6) == 0) {
            char *phone = strdup(line + 6);
            resume->phone = phone;
        }
        // Parse the skills
        else if (strncmp(line, "Skills:", 7) == 0) {
            char *skills = strdup(line + 7);
            char *skill;
            int i = 0;
            while ((skill = strtok(skills, ", ")) != NULL) {
                resume->skills[i] = strdup(skill);
                i++;
            }
        }
        // Parse the years of experience
        else if (strncmp(line, "Years of Experience:", 19) == 0) {
            int years_of_experience = atoi(line + 19);
            resume->years_of_experience = years_of_experience;
        }
    }

    fclose(file);

    return resume;
}

// Print a resume
void print_resume(resume_t *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for (int i = 0; i < 10; i++) {
        if (resume->skills[i] != NULL) {
            printf("%s, ", resume->skills[i]);
        }
    }
    printf("\n");
    printf("Years of Experience: %d\n", resume->years_of_experience);
}

// Main function
int main() {
    // Parse the resume file
    resume_t *resume = parse_resume("resume.txt");
    if (resume == NULL) {
        printf("Error parsing resume file.\n");
        return 1;
    }

    // Print the resume
    print_resume(resume);

    // Free the resume data
    free(resume->name);
    free(resume->email);
    free(resume->phone);
    for (int i = 0; i < 10; i++) {
        if (resume->skills[i] != NULL) {
            free(resume->skills[i]);
        }
    }
    free(resume);

    return 0;
}