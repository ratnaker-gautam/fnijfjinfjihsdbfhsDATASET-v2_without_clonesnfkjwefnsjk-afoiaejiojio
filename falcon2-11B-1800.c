//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

struct resume {
    char name[100];
    char email[100];
    char phone[20];
    char education[1000];
};

void extract_resume(FILE* resume_file, struct resume* resume) {
    char line[1000];
    char* fields[6];
    int num_fields = 0;
    while (fgets(line, sizeof(line), resume_file)) {
        char* p;
        int i = 0;
        for (p = strtok(line, " \n"); p!= NULL; p = strtok(NULL, " \n")) {
            fields[i] = p;
            num_fields++;
            if (num_fields > 6) break;
        }
    }

    for (int i = 0; i < num_fields; i++) {
        if (strcmp(fields[i], "name") == 0)
            strcpy(resume->name, fields[i + 1]);
        else if (strcmp(fields[i], "email") == 0)
            strcpy(resume->email, fields[i + 1]);
        else if (strcmp(fields[i], "phone") == 0)
            strcpy(resume->phone, fields[i + 1]);
        else if (strcmp(fields[i], "education") == 0) {
            char* start = fields[i + 1];
            char* end = strstr(start, "\n");
            strncpy(resume->education, start, end - start);
            resume->education[end - start] = '\0';
        }
    }
}

int main() {
    struct resume resume;
    FILE* resume_file = fopen("resume.txt", "r");
    if (resume_file == NULL) {
        perror("Error opening file");
        return 1;
    }

    extract_resume(resume_file, &resume);
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Education: %s\n", resume.education);

    fclose(resume_file);
    return 0;
}