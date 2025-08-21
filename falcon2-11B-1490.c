//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    char degree[50];
    char university[50];
    char year[10];
    char city[50];
    char country[50];
} Education;

typedef struct {
    char name[50];
    char company[50];
    char position[50];
    char year[10];
    char city[50];
    char country[50];
} WorkExperience;

void parseResume(char *resume) {
    char *line;
    char *token;
    char *name;
    char *degree;
    char *university;
    char *year;
    char *city;
    char *country;
    char *name2;
    char *company;
    char *position;
    char *year2;
    char *city2;
    char *country2;

    line = strtok(resume, "\n");
    while (line!= NULL) {
        if (strstr(line, "Education")!= NULL) {
            token = strtok(line, ":");
            name = strtok(NULL, ":");
            degree = strtok(NULL, ":");
            university = strtok(NULL, ":");
            year = strtok(NULL, ":");
            city = strtok(NULL, ":");
            country = strtok(NULL, ":");

            Education *education = malloc(sizeof(Education));
            strcpy(education->name, name);
            strcpy(education->degree, degree);
            strcpy(education->university, university);
            strcpy(education->year, year);
            strcpy(education->city, city);
            strcpy(education->country, country);

            addEducation(education);
        } else if (strstr(line, "WorkExperience")!= NULL) {
            token = strtok(line, ":");
            name2 = strtok(NULL, ":");
            company = strtok(NULL, ":");
            position = strtok(NULL, ":");
            year2 = strtok(NULL, ":");
            city2 = strtok(NULL, ":");
            country2 = strtok(NULL, ":");

            WorkExperience *workExperience = malloc(sizeof(WorkExperience));
            strcpy(workExperience->name, name2);
            strcpy(workExperience->company, company);
            strcpy(workExperience->position, position);
            strcpy(workExperience->year, year2);
            strcpy(workExperience->city, city2);
            strcpy(workExperience->country, country2);

            addWorkExperience(workExperience);
        }

        line = strtok(NULL, "\n");
    }
}

void addEducation(Education *education) {
    printf("Name: %s\n", education->name);
    printf("Degree: %s\n", education->degree);
    printf("University: %s\n", education->university);
    printf("Year: %s\n", education->year);
    printf("City: %s\n", education->city);
    printf("Country: %s\n\n", education->country);
}

void addWorkExperience(WorkExperience *workExperience) {
    printf("Name: %s\n", workExperience->name);
    printf("Company: %s\n", workExperience->company);
    printf("Position: %s\n", workExperience->position);
    printf("Year: %s\n", workExperience->year);
    printf("City: %s\n", workExperience->city);
    printf("Country: %s\n\n", workExperience->country);
}

int main() {
    char resume[] = "Education: Name: John Doe\n"
                    "Degree: Bachelor of Science\n"
                    "University: ABC University\n"
                    "Year: 2010\n"
                    "City: New York\n"
                    "Country: USA\n\n"
                    "WorkExperience: Name: Jane Doe\n"
                    "Company: XYZ Corp\n"
                    "Position: Software Engineer\n"
                    "Year: 2015\n"
                    "City: San Francisco\n"
                    "Country: USA\n";

    parseResume(resume);

    return 0;
}