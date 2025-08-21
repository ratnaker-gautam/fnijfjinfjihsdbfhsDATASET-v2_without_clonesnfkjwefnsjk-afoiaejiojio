//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10

typedef struct {
    char name[50];
    char email[50];
    char skills[MAX_SKILLS][50];
    int skill_count;
} Resume;

void init_resume(Resume *resume) {
    memset(resume, 0, sizeof(Resume));
}

void parse_line(const char *line, Resume *resume) {
    if (strncmp(line, "Name: ", 6) == 0) {
        sscanf(line + 6, "%49[^\n]", resume->name);
    } else if (strncmp(line, "Email: ", 7) == 0) {
        sscanf(line + 7, "%49[^\n]", resume->email);
    } else if (strncmp(line, "Skills: ", 8) == 0) {
        char *token = strtok((char *)(line + 8), ",");
        while (token != NULL && resume->skill_count < MAX_SKILLS) {
            sscanf(token, "%49s", resume->skills[resume->skill_count++]);
            token = strtok(NULL, ",");
        }
    }
}

void print_resume(const Resume *resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

int read_resume_file(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        parse_line(line, resume);
    }

    fclose(file);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <resume-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Resume resume;
    init_resume(&resume);
    
    if (read_resume_file(argv[1], &resume) != 0) {
        return EXIT_FAILURE;
    }

    print_resume(&resume);
    return EXIT_SUCCESS;
}