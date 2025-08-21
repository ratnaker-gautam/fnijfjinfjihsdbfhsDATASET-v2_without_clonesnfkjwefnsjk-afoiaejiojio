//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    char contact[100];
    char education[200];
    char* experiences;
} ResumeData;

int main() {
    FILE *fp;
    char line[1024];
    ResumeData resume;
    int len = 0;

    fp = fopen("resume.txt", "r");

    if (fp == NULL) {
        printf("Error: Unable to open resume file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "Name:") || strstr(line, "name:")) {
            sscanf(line, "Name: %[^:]", resume.name);
        } else if (strstr(line, "Contact:") || strstr(line, "contact:")) {
            sscanf(line, "Contact: %[^:]", resume.contact);
        } else if (strstr(line, "Education:") || strstr(line, "education:")) {
            strcpy(resume.education, line + strlen("Education: ") + 1);
        } else if (strstr(line, "Experience:") || strstr(line, "experience:")) {
            if (len > 0) {
                resume.experiences = (char*)realloc(resume.experiences, len + strlen(line) + 1);
                strcat(resume.experiences, line);
                strcat(resume.experiences, "\n");
            } else {
                resume.experiences = (char*)calloc(1, sizeof(char) * (strlen(line) + 1));
                strcpy(resume.experiences, line);
            }
            len += strlen(line) + 1;
        }
    }

    fclose(fp);

    printf("Name: %s\n", resume.name);
    printf("Contact: %s\n", resume.contact);
    printf("Education:\n%s\n", resume.education);
    printf("Experience:\n%s", resume.experiences);

    free(resume.experiences);

    return 0;
}