//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: optimized
#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

// Structure to store candidate information.
typedef struct {
    char *name;
    char *email;
    char *phone;
    char *skills;
    char *experience;
    char *education;
} Candidate;

// Function to parse a line of text and extract candidate information.
// Returns a pointer to a new Candidate struct if successful, NULL otherwise.
Candidate *parse_line(char *line)
{
    Candidate *candidate = malloc(sizeof(Candidate));
    if (!candidate) {
        perror("malloc");
        return NULL;
    }

    // Allocate memory for each field.
    candidate->name = malloc(strlen(line) + 1);
    if (!candidate->name) {
        perror("malloc");
        free(candidate);
        return NULL;
    }

    candidate->email = malloc(strlen(line) + 1);
    if (!candidate->email) {
        perror("malloc");
        free(candidate->name);
        free(candidate);
        return NULL;
    }

    candidate->phone = malloc(strlen(line) + 1);
    if (!candidate->phone) {
        perror("malloc");
        free(candidate->name);
        free(candidate->email);
        free(candidate);
        return NULL;
    }

    candidate->skills = malloc(strlen(line) + 1);
    if (!candidate->skills) {
        perror("malloc");
        free(candidate->name);
        free(candidate->email);
        free(candidate->phone);
        free(candidate);
        return NULL;
    }

    candidate->experience = malloc(strlen(line) + 1);
    if (!candidate->experience) {
        perror("malloc");
        free(candidate->name);
        free(candidate->email);
        free(candidate->phone);
        free(candidate->skills);
        free(candidate);
        return NULL;
    }

    candidate->education = malloc(strlen(line) + 1);
    if (!candidate->education) {
        perror("malloc");
        free(candidate->name);
        free(candidate->email);
        free(candidate->phone);
        free(candidate->skills);
        free(candidate->experience);
        free(candidate);
        return NULL;
    }

    // Parse each field.
    char *start = line;
    char *end = strchr(start, ':');
    if (!end) {
        fprintf(stderr, "Error: Invalid line format: %s\n", line);
        free(candidate->name);
        free(candidate->email);
        free(candidate->phone);
        free(candidate->skills);
        free(candidate->experience);
        free(candidate->education);
        free(candidate);
        return NULL;
    }

    *end = '\0';
    strcpy(candidate->name, start);

    start = end + 1;
    end = strchr(start, ':');
    if (!end) {
        fprintf(stderr, "Error: Invalid line format: %s\n", line);
        free(candidate->name);
        free(candidate->email);
        free(candidate->phone);
        free(candidate->skills);
        free(candidate->experience);
        free(candidate->education);
        free(candidate);
        return NULL;
    }

    *end = '\0';
    strcpy(candidate->email, start);

    start = end + 1;
    end = strchr(start, ':');
    if (!end) {
        fprintf(stderr, "Error: Invalid line format: %s\n", line);
        free(candidate->name);
        free(candidate->email);
        free(candidate->phone);
        free(candidate->skills);
        free(candidate->experience);
        free(candidate->education);
        free(candidate);
        return NULL;
    }

    *end = '\0';
    strcpy(candidate->phone, start);

    start = end + 1;
    end = strchr(start, ':');
    if (!end) {
        fprintf(stderr, "Error: Invalid line format: %s\n", line);
        free(candidate->name);
        free(candidate->email);
        free(candidate->phone);
        free(candidate->skills);
        free(candidate->experience);
        free(candidate->education);
        free(candidate);
        return NULL;
    }

    *end = '\0';
    strcpy(candidate->skills, start);

    start = end + 1;
    end = strchr(start, ':');
    if (!end) {
        fprintf(stderr, "Error: Invalid line format: %s\n", line);
        free(candidate->name);
        free(candidate->email);
        free(candidate->phone);
        free(candidate->skills);
        free(candidate->experience);
        free(candidate->education);
        free(candidate);
        return NULL;
    }

    *end = '\0';
    strcpy(candidate->experience, start);

    start = end + 1;
    end = strchr(start, ':');
    if (!end) {
        fprintf(stderr, "Error: Invalid line format: %s\n", line);
        free(candidate->name);
        free(candidate->email);
        free(candidate->phone);
        free(candidate->skills);
        free(candidate->experience);
        free(candidate->education);
        free(candidate);
        return NULL;
    }

    *end = '\0';
    strcpy(candidate->education, start);

    return candidate;
}

// Function to print candidate information.
void print_candidate(Candidate *candidate)
{
    printf("Name: %s\n", candidate->name);
    printf("Email: %s\n", candidate->email);
    printf("Phone: %s\n", candidate->phone);
    printf("Skills: %s\n", candidate->skills);
    printf("Experience: %s\n", candidate->experience);
    printf("Education: %s\n", candidate->education);
    printf("\n");
}

// Main function.
int main(int argc, char *argv[])
{
    // Check arguments.
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open file.
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("fopen");
        return 1;
    }

    // Read and parse each line of the file.
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Remove newline character.
        line[strcspn(line, "\n")] = '\0';

        // Parse line.
        Candidate *candidate = parse_line(line);
        if (!candidate) {
            fprintf(stderr, "Error: Invalid line: %s\n", line);
            continue;
        }

        // Print candidate information.
        print_candidate(candidate);

        // Free candidate.
        free(candidate->name);
        free(candidate->email);
        free(candidate->phone);
        free(candidate->skills);
        free(candidate->experience);
        free(candidate->education);
        free(candidate);
    }

    // Close file.
    fclose(file);

    return 0;
}