//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 1024

typedef struct {
    char name[100];
    char email[100];
    char phone[20];
    char education[200];
    char skills[200];
    char experience[300];
} Resume;

void parse_line(char *line, Resume *resume) {
    if (strncmp(line, "Name:", 5) == 0) {
        sscanf(line + 5, "%[^\n]", resume->name);
    } else if (strncmp(line, "Email:", 6) == 0) {
        sscanf(line + 6, "%[^\n]", resume->email);
    } else if (strncmp(line, "Phone:", 6) == 0) {
        sscanf(line + 6, "%[^\n]", resume->phone);
    } else if (strncmp(line, "Education:", 11) == 0) {
        sscanf(line + 11, "%[^\n]", resume->education);
    } else if (strncmp(line, "Skills:", 7) == 0) {
        sscanf(line + 7, "%[^\n]", resume->skills);
    } else if (strncmp(line, "Experience:", 11) == 0) {
        sscanf(line + 11, "%[^\n]", resume->experience);
    }
}

int read_resumes(const char *filename, Resume *resumes) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    int resume_count = 0;
    Resume resume;

    while (fgets(line, MAX_LINE_LENGTH, file)) {
        if (strncmp(line, "Name:", 5) == 0 && resume_count < MAX_RESUMES) {
            if (resume_count > 0) {  // Save the previous resume before starting a new one
                resumes[resume_count - 1] = resume;
            }
            memset(&resume, 0, sizeof(Resume)); // Reset resume for new entry
            parse_line(line, &resume);
            resume_count++;
        } else {
            parse_line(line, &resume);
        }
    }
    if (resume_count > 0) {  // save the last resume at the end of the file
        resumes[resume_count - 1] = resume;
    }

    fclose(file);
    return resume_count;
}

void print_resume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education: %s\n", resume->education);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("\n");
}

void display_resumes(const Resume *resumes, int count) {
    for (int i = 0; i < count; ++i) {
        printf("Resume %d:\n", i + 1);
        print_resume(&resumes[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resumes_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resumes[MAX_RESUMES];
    int resume_count = read_resumes(argv[1], resumes);
    if (resume_count < 0) {
        return EXIT_FAILURE;
    }

    display_resumes(resumes, resume_count);

    return EXIT_SUCCESS;
}