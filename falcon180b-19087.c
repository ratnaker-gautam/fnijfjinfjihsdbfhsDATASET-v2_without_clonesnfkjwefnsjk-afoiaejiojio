//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: recursive
#include <stdio.h>
#include <string.h>

#define MAX_SECTIONS 10

typedef struct {
    char name[100];
    char value[100];
} Section;

typedef struct {
    int numSections;
    Section sections[MAX_SECTIONS];
} Resume;

Resume parseResume(char* input) {
    Resume resume;
    char* sectionName = NULL;
    char* sectionValue = NULL;
    int numSections = 0;

    char* line = strtok(input, "\n");
    while (line!= NULL) {
        if (strstr(line, ":")!= NULL) {
            sectionName = strtok(line, ":");
            sectionValue = strtok(NULL, "\n");

            if (numSections >= MAX_SECTIONS) {
                printf("Error: Maximum number of sections exceeded.\n");
                return resume;
            }

            strcpy(resume.sections[numSections].name, sectionName);
            strcpy(resume.sections[numSections].value, sectionValue);
            numSections++;
        }
        line = strtok(NULL, "\n");
    }

    resume.numSections = numSections;
    return resume;
}

void printResume(Resume* resume) {
    printf("Name: %s\n", resume->sections[0].value);
    printf("Email: %s\n", resume->sections[1].value);
    printf("Phone: %s\n", resume->sections[2].value);
    printf("Objective: %s\n", resume->sections[3].value);
}

int main() {
    char* input = "Name: John Doe\nEmail: john.doe@example.com\nPhone: 555-555-5555\nObjective: To obtain a challenging position in a dynamic organization where I can utilize my skills and experience.\n";
    Resume resume = parseResume(input);
    printResume(&resume);
    return 0;
}