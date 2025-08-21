//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_RESUME_LENGTH 100000

typedef struct {
    char name[100];
    char email[100];
    char phone[100];
    char address[200];
    char education[100];
    char experience[100];
} resume;

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char resume_buffer[MAX_RESUME_LENGTH];
    int resume_index = 0;
    int name_index = 0;
    int email_index = 0;
    int phone_index = 0;
    int address_index = 0;
    int education_index = 0;
    int experience_index = 0;
    resume person;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open file\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        strcat(resume_buffer, line);
        resume_index += strlen(line);
        if (resume_index >= MAX_RESUME_LENGTH) {
            printf("Error: Resume is too long\n");
            return 1;
        }
    }

    fclose(fp);

    name_index = strstr(resume_buffer, "Name:") - resume_buffer;
    strcpy(person.name, &resume_buffer[name_index + 6]);

    email_index = strstr(resume_buffer, "Email:") - resume_buffer;
    strcpy(person.email, &resume_buffer[email_index + 7]);

    phone_index = strstr(resume_buffer, "Phone:") - resume_buffer;
    strcpy(person.phone, &resume_buffer[phone_index + 6]);

    address_index = strstr(resume_buffer, "Address:") - resume_buffer;
    strcpy(person.address, &resume_buffer[address_index + 8]);

    education_index = strstr(resume_buffer, "Education:") - resume_buffer;
    strcpy(person.education, &resume_buffer[education_index + 9]);

    experience_index = strstr(resume_buffer, "Experience:") - resume_buffer;
    strcpy(person.experience, &resume_buffer[experience_index + 9]);

    printf("Name: %s\n", person.name);
    printf("Email: %s\n", person.email);
    printf("Phone: %s\n", person.phone);
    printf("Address: %s\n", person.address);
    printf("Education: %s\n", person.education);
    printf("Experience: %s\n", person.experience);

    return 0;
}