//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 10
#define MAX_KEYWORD_LENGTH 20

typedef struct {
    char name[MAX_KEYWORD_LENGTH];
    int length;
} Keyword;

typedef struct {
    char firstName[MAX_LINE_LENGTH];
    char lastName[MAX_LINE_LENGTH];
    char email[MAX_LINE_LENGTH];
    char phone[MAX_LINE_LENGTH];
    int numKeywords;
    Keyword keywords[MAX_KEYWORDS];
} Resume;

int readResume(Resume *resume) {
    char line[MAX_LINE_LENGTH];
    FILE *file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    int numKeywords = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (numKeywords >= MAX_KEYWORDS) {
            printf("Error: Too many keywords.\n");
            fclose(file);
            return 1;
        }

        char *token = strtok(line, " \n\r\t");
        while (token!= NULL) {
            if (strlen(token) >= MAX_KEYWORD_LENGTH) {
                printf("Error: Keyword too long.\n");
                fclose(file);
                return 1;
            }

            int i;
            for (i = 0; i < numKeywords; i++) {
                if (strcmp(token, resume->keywords[i].name) == 0) {
                    break;
                }
            }

            if (i == numKeywords) {
                strcpy(resume->keywords[numKeywords].name, token);
                resume->keywords[numKeywords].length = strlen(token);
                numKeywords++;
            }

            token = strtok(NULL, " \n\r\t");
        }
    }

    fclose(file);
    return 0;
}

int main() {
    Resume resume;
    readResume(&resume);

    printf("First name: %s\n", resume.firstName);
    printf("Last name: %s\n", resume.lastName);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);

    printf("Keywords:\n");
    int i;
    for (i = 0; i < resume.numKeywords; i++) {
        printf("%s (%d)\n", resume.keywords[i].name, resume.keywords[i].length);
    }

    return 0;
}