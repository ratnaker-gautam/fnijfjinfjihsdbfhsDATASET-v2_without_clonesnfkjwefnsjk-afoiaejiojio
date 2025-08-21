//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256
#define NAME_LENGTH 100
#define EMAIL_LENGTH 100
#define PHONE_LENGTH 20
#define SKILLS_LENGTH 500
#define EXPERIENCE_LENGTH 500

typedef struct {
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
    char phone[PHONE_LENGTH];
    char skills[SKILLS_LENGTH];
    char experience[EXPERIENCE_LENGTH];
} Resume;

Resume resumes[MAX_RESUMES];
int resume_count = 0;

void parse_resume(const char *file_path) {
    FILE *file = fopen(file_path, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    Resume resume;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "Name: %[^\n]", resume.name);
        } else if (strstr(line, "Email:") != NULL) {
            sscanf(line, "Email: %[^\n]", resume.email);
        } else if (strstr(line, "Phone:") != NULL) {
            sscanf(line, "Phone: %[^\n]", resume.phone);
        } else if (strstr(line, "Skills:") != NULL) {
            sscanf(line, "Skills: %[^\n]", resume.skills);
        } else if (strstr(line, "Experience:") != NULL) {
            sscanf(line, "Experience: %[^\n]", resume.experience);
        }
    }

    resumes[resume_count++] = resume;
    fclose(file);
}

void display_resumes() {
    for (int i = 0; i < resume_count; i++) {
        printf("Resume %d:\n", i + 1);
        printf("Name: %s\n", resumes[i].name);
        printf("Email: %s\n", resumes[i].email);
        printf("Phone: %s\n", resumes[i].phone);
        printf("Skills: %s\n", resumes[i].skills);
        printf("Experience: %s\n", resumes[i].experience);
        printf("\n");
    }
}

void save_resumes_to_file(const char *output_file) {
    FILE *file = fopen(output_file, "w");
    if (file == NULL) {
        perror("Error opening output file");
        return;
    }

    for (int i = 0; i < resume_count; i++) {
        fprintf(file, "Resume %d:\n", i + 1);
        fprintf(file, "Name: %s\n", resumes[i].name);
        fprintf(file, "Email: %s\n", resumes[i].email);
        fprintf(file, "Phone: %s\n", resumes[i].phone);
        fprintf(file, "Skills: %s\n", resumes[i].skills);
        fprintf(file, "Experience: %s\n", resumes[i].experience);
        fprintf(file, "\n");
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume_file1> <resume_file2> ... <resume_fileN>\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        parse_resume(argv[i]);
    }

    printf("Parsed Resumes:\n");
    display_resumes();

    save_resumes_to_file("compiled_resumes.txt");
    printf("All resumes saved to compiled_resumes.txt\n");

    return EXIT_SUCCESS;
}