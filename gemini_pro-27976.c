//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the resume struct
typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *skills;
    char *experience;
    char *education;
} resume;

// Define the resume parser function
resume *parse_resume(char *filename) {
    // Open the resume file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening resume file");
        return NULL;
    }

    // Read the resume file into a buffer
    char *buffer = NULL;
    size_t len = 0;
    ssize_t read = getline(&buffer, &len, file);
    if (read == -1) {
        perror("Error reading resume file");
        free(buffer);
        fclose(file);
        return NULL;
    }

    // Parse the resume buffer
    resume *resume = malloc(sizeof(resume));
    if (resume == NULL) {
        perror("Error allocating memory for resume");
        free(buffer);
        fclose(file);
        return NULL;
    }

    // Parse the name
    char *name = strtok(buffer, "\n");
    if (name == NULL) {
        perror("Error parsing name");
        free(resume);
        free(buffer);
        fclose(file);
        return NULL;
    }
    resume->name = strdup(name);

    // Parse the email
    char *email = strtok(NULL, "\n");
    if (email == NULL) {
        perror("Error parsing email");
        free(resume);
        free(buffer);
        fclose(file);
        return NULL;
    }
    resume->email = strdup(email);

    // Parse the phone
    char *phone = strtok(NULL, "\n");
    if (phone == NULL) {
        perror("Error parsing phone");
        free(resume);
        free(buffer);
        fclose(file);
        return NULL;
    }
    resume->phone = strdup(phone);

    // Parse the skills
    char *skills = strtok(NULL, "\n");
    if (skills == NULL) {
        perror("Error parsing skills");
        free(resume);
        free(buffer);
        fclose(file);
        return NULL;
    }
    resume->skills = strdup(skills);

    // Parse the experience
    char *experience = strtok(NULL, "\n");
    if (experience == NULL) {
        perror("Error parsing experience");
        free(resume);
        free(buffer);
        fclose(file);
        return NULL;
    }
    resume->experience = strdup(experience);

    // Parse the education
    char *education = strtok(NULL, "\n");
    if (education == NULL) {
        perror("Error parsing education");
        free(resume);
        free(buffer);
        fclose(file);
        return NULL;
    }
    resume->education = strdup(education);

    // Close the resume file
    fclose(file);

    // Return the resume
    return resume;
}

// Define the main function
int main(int argc, char *argv[]) {
    // Check the number of arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Parse the resume
    resume *resume = parse_resume(argv[1]);
    if (resume == NULL) {
        return EXIT_FAILURE;
    }

    // Print the resume
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);

    // Free the resume
    free(resume->name);
    free(resume->email);
    free(resume->phone);
    free(resume->skills);
    free(resume->experience);
    free(resume->education);
    free(resume);

    return EXIT_SUCCESS;
}