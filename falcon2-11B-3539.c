//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
} Resume;

Resume* parseResume(char* resume) {
    Resume* resume_data = (Resume*) malloc(sizeof(Resume));

    if (resume == NULL || resume_data == NULL) {
        printf("Error: Invalid resume or memory allocation failed\n");
        return NULL;
    }

    char* token = strtok(resume, " \t");

    while (token!= NULL) {
        if (strlen(token) == MAX_NAME_LENGTH) {
            strncpy(resume_data->name, token, MAX_NAME_LENGTH);
            token = strtok(NULL, " \t");
            continue;
        }

        if (strlen(token) == MAX_PHONE_LENGTH) {
            strncpy(resume_data->phone, token, MAX_PHONE_LENGTH);
            token = strtok(NULL, " \t");
            continue;
        }
    }

    return resume_data;
}

int main() {
    char resume[] = "John Doe\t123-456-7890\nJane Smith\t987-654-3210";
    Resume* parsed_resume = parseResume(resume);

    if (parsed_resume!= NULL) {
        printf("Name: %s\nPhone: %s\n", parsed_resume->name, parsed_resume->phone);
        free(parsed_resume);
    }

    return 0;
}