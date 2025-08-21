//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10

typedef struct {
    char name[100];
    char email[100];
    char phone[15];
    char skills[MAX_SKILLS][50];
    int skill_count;
} Resume;

void parse_resume(FILE *file, Resume *resume) {
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:") != NULL) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:") != NULL) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Skills:") != NULL) {
            char *token = strtok(line + 7, ",");
            resume->skill_count = 0;
            while (token != NULL && resume->skill_count < MAX_SKILLS) {
                sscanf(token, " %[^\n]", resume->skills[resume->skill_count]);
                resume->skill_count++;
                token = strtok(NULL, ",");
            }
        }
    }
}

void print_resume(const Resume *resume) {
    printf("Parsed Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        if (i > 0) printf(", ");
        printf("%s", resume->skills[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    Resume resume;
    memset(&resume, 0, sizeof(Resume)); // Initialize resume structure

    parse_resume(file, &resume);
    fclose(file); // Close the file after parsing

    print_resume(&resume); // Output parsed resume
    return EXIT_SUCCESS;
}