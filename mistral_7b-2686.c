//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    char contact[30];
    char email[50];
    char address[100];
    char education[100];
    char skills[200];
} ResumeData;

void parse_line(char *line, ResumeData *data) {
    char *token;

    if (strstr(line, "Name:") || strstr(line, "name:")) {
        token = strtok(line, ":");
        strcpy(data->name, token);
        token = strtok(NULL, "\n");
        strcpy(data->name + strlen(data->name), token);
    }

    if (strstr(line, "Contact:") || strstr(line, "contact:")) {
        token = strtok(line, ":");
        strcpy(data->contact, token);
    }

    if (strstr(line, "Email:") || strstr(line, "email:")) {
        token = strtok(line, ":");
        strcpy(data->email, token);
    }

    if (strstr(line, "Address:") || strstr(line, "address:")) {
        token = strtok(line, ":");
        strcpy(data->address, token);
        token = strtok(NULL, "\n");
        strcat(data->address, token);
    }

    if (strstr(line, "Education:") || strstr(line, "education:")) {
        strcpy(data->education, line);
    }

    if (strstr(line, "Skills:") || strstr(line, "skills:")) {
        strcpy(data->skills, line);
    }
}

int main(int argc, char *argv[]) {
    FILE *resume;
    ResumeData data;
    char line[256];

    if (argc != 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }

    resume = fopen(argv[1], "r");

    if (resume == NULL) {
        printf("Could not open resume file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), resume)) {
        parse_line(line, &data);
    }

    printf("Name: %s\n", data.name);
    printf("Contact: %s\n", data.contact);
    printf("Email: %s\n", data.email);
    printf("Address: %s\n", data.address);
    printf("Education: %s\n", data.education);
    printf("Skills: %s\n", data.skills);

    fclose(resume);
    return 0;
}