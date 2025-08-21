//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_RESUMES 100
#define MAX_SKILLS 10

typedef struct {
    char name[100];
    char email[100];
    char phone[20];
    char skills[MAX_SKILLS][50];
    int skill_count;
} Resume;

// Function prototypes
void parse_resume(const char* filename, Resume* resumes, int* resume_count);
void parse_line(char* line, Resume* resume);
void print_resumes(Resume* resumes, int resume_count);
void add_skill(Resume* resume, const char* skill);
int is_empty_line(const char* line);

int main(int argc, char* argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    parse_resume(argv[1], resumes, &resume_count);
    print_resumes(resumes, resume_count);

    return EXIT_SUCCESS;
}

void parse_resume(const char* filename, Resume* resumes, int* resume_count) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    Resume current_resume;
    memset(&current_resume, 0, sizeof(Resume));

    while (fgets(line, sizeof(line), file)) {
        if (is_empty_line(line)) {
            continue; // Skip empty lines
        }
        
        if (strncmp(line, "End of Resume", 13) == 0) {
            resumes[*resume_count] = current_resume;
            (*resume_count)++;
            memset(&current_resume, 0, sizeof(Resume)); // Reset for next resume
            continue;
        }
        
        parse_line(line, &current_resume);
    }

    fclose(file);
}

void parse_line(char* line, Resume* resume) {
    // Trimming newline characters
    line[strcspn(line, "\n")] = 0; 

    if (strncmp(line, "Name:", 5) == 0) {
        sscanf(line + 5, "%99[^\n]", resume->name);
    } else if (strncmp(line, "Email:", 6) == 0) {
        sscanf(line + 6, "%99[^\n]", resume->email);
    } else if (strncmp(line, "Phone:", 6) == 0) {
        sscanf(line + 6, "%19[^\n]", resume->phone);
    } else if (strncmp(line, "Skill:", 6) == 0) {
        char skill[50];
        sscanf(line + 6, "%49[^\n]", skill);
        add_skill(resume, skill);
    }
}

void add_skill(Resume* resume, const char* skill) {
    if (resume->skill_count < MAX_SKILLS) {
        strncpy(resume->skills[resume->skill_count], skill, 50);
        resume->skill_count++;
    } else {
        fprintf(stderr, "Max skills reached for %s\n", resume->name);
    }
}

int is_empty_line(const char* line) {
    for (int i = 0; i < strlen(line); i++) {
        if (!isspace(line[i])) {
            return 0; // Not an empty line
        }
    }
    return 1; // Empty line
}

void print_resumes(Resume* resumes, int resume_count) {
    for (int i = 0; i < resume_count; i++) {
        printf("Resume %d:\n", i + 1);
        printf("Name: %s\n", resumes[i].name);
        printf("Email: %s\n", resumes[i].email);
        printf("Phone: %s\n", resumes[i].phone);
        printf("Skills: ");
        for (int j = 0; j < resumes[i].skill_count; j++) {
            printf("%s", resumes[i].skills[j]);
            if (j < resumes[i].skill_count - 1) {
                printf(", ");
            }
        }
        printf("\n");
        printf("End of Resume\n\n");
    }
}