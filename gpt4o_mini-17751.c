//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define MAX_SECTIONS 4
#define MAX_SKILLS 10

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char phone[MAX_LENGTH];
    char education[MAX_LENGTH];
    char skills[MAX_SKILLS][MAX_LENGTH];
    int skillCount;
    char experience[MAX_LENGTH];
} Resume;

void parseResume(const char* filename, Resume* resume) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:") != NULL) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:") != NULL) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Education:") != NULL) {
            sscanf(line, "Education: %[^\n]", resume->education);
        } else if (strstr(line, "Skills:") != NULL) {
            char* token = strtok(line + 7, ",");
            while (token != NULL && resume->skillCount < MAX_SKILLS) {
                strncpy(resume->skills[resume->skillCount], token, MAX_LENGTH);
                resume->skillCount++;
                token = strtok(NULL, ",");
            }
        } else if (strstr(line, "Experience:") != NULL) {
            sscanf(line, "Experience: %[^\n]", resume->experience);
        }
    }

    fclose(file);
}

void displayResume(const Resume* resume) {
    printf("------- Resume -------\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education: %s\n", resume->education);

    printf("Skills: ");
    for (int i = 0; i < resume->skillCount; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skillCount - 1) {
            printf(", ");
        }
    }
    printf("\n");

    printf("Experience: %s\n", resume->experience);
    printf("-----------------------\n");
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resume;
    resume.skillCount = 0;  // Initialize skill count

    // Parse the resume from the provided file
    parseResume(argv[1], &resume);

    // Display the parsed resume
    displayResume(&resume);

    return EXIT_SUCCESS;
}