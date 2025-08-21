//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

typedef struct {
    char* name;
    char* address;
    char* phone;
    char* email;
    char* skills[10];
} Resume;

int parse_resume(const char* filename, Resume* resume) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Failed to open file: %s\n", filename);
        return -1;
    }

    char line[100];
    int index = 0;

    while (fgets(line, sizeof(line), file)) {
        if (index == 0) {
            // Name
            size_t len = strlen(line);
            if (len > 0 && line[len - 1] == '\n') {
                line[len - 1] = '\0';
            }
            resume->name = strdup(line);
        } else if (index == 1) {
            // Address
            size_t len = strlen(line);
            if (len > 0 && line[len - 1] == '\n') {
                line[len - 1] = '\0';
            }
            resume->address = strdup(line);
        } else if (index == 2) {
            // Phone
            size_t len = strlen(line);
            if (len > 0 && line[len - 1] == '\n') {
                line[len - 1] = '\0';
            }
            resume->phone = strdup(line);
        } else if (index == 3) {
            // Email
            size_t len = strlen(line);
            if (len > 0 && line[len - 1] == '\n') {
                line[len - 1] = '\0';
            }
            resume->email = strdup(line);
        } else if (index == 4) {
            // Skills
            char* skill = strdup(line);
            strtok(skill, ", \n");
            resume->skills[index - 4] = skill;
        }

        index++;
    }

    fclose(file);

    return 0;
}

int main() {
    Resume resume;
    parse_resume("resume.txt", &resume);

    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Phone: %s\n", resume.phone);
    printf("Email: %s\n", resume.email);
    printf("Skills: ");
    for (int i = 0; i < 10; i++) {
        if (resume.skills[i]!= NULL) {
            printf("%s ", resume.skills[i]);
        }
    }
    printf("\n");

    return 0;
}