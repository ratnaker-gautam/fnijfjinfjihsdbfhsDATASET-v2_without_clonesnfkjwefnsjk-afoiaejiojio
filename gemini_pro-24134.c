//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Elementary, my dear Watson!
typedef struct {
    char *name;
    char *skills;
    char *experience;
    char *education;
} Resume;

// The game is afoot!
Resume *parse_resume(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s.\n", filename);
        return NULL;
    }

    Resume *resume = malloc(sizeof(Resume));
    if (resume == NULL) {
        printf("Error: Could not allocate memory for resume.\n");
        fclose(fp);
        return NULL;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Is it the name?
        if (strstr(line, "Name:") != NULL) {
            resume->name = strdup(line + 5);
        }
        // Or the skills?
        else if (strstr(line, "Skills:") != NULL) {
            resume->skills = strdup(line + 7);
        }
        // Or the experience?
        else if (strstr(line, "Experience:") != NULL) {
            resume->experience = strdup(line + 11);
        }
        // Or the education?
        else if (strstr(line, "Education:") != NULL) {
            resume->education = strdup(line + 10);
        }
    }

    fclose(fp);
    return resume;
}

// The case is closed!
void print_resume(Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);
}

// The curtain falls...
void free_resume(Resume *resume) {
    free(resume->name);
    free(resume->skills);
    free(resume->experience);
    free(resume->education);
    free(resume);
}

// The grand finale!
int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume *resume = parse_resume(argv[1]);
    if (resume == NULL) {
        return EXIT_FAILURE;
    }

    print_resume(resume);
    free_resume(resume);

    return EXIT_SUCCESS;
}