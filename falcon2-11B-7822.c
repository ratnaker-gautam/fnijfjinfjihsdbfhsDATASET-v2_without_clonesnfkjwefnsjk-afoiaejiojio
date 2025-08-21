//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Resume {
    char* name;
    char* email;
    char* phone;
    char* jobTitle;
    char* company;
    char* experience;
    char* education;
    char* skills;
};

struct Resume* parseResume(char* resume) {
    struct Resume* resumeObj = NULL;
    char* currentLine = strtok(resume, "\n");
    char* fields[8];

    while (currentLine!= NULL) {
        char* field = strtok(currentLine, ",");
        fields[0] = field;
        currentLine = strtok(NULL, ",");
        fields[1] = currentLine;
        currentLine = strtok(NULL, ",");
        fields[2] = currentLine;
        currentLine = strtok(NULL, ",");
        fields[3] = currentLine;
        currentLine = strtok(NULL, ",");
        fields[4] = currentLine;
        currentLine = strtok(NULL, ",");
        fields[5] = currentLine;
        currentLine = strtok(NULL, ",");
        fields[6] = currentLine;
        currentLine = strtok(NULL, ",");
        fields[7] = currentLine;

        resumeObj = (struct Resume*)malloc(sizeof(struct Resume));
        resumeObj->name = strdup(fields[0]);
        resumeObj->email = strdup(fields[1]);
        resumeObj->phone = strdup(fields[2]);
        resumeObj->jobTitle = strdup(fields[3]);
        resumeObj->company = strdup(fields[4]);
        resumeObj->experience = strdup(fields[5]);
        resumeObj->education = strdup(fields[6]);
        resumeObj->skills = strdup(fields[7]);

        currentLine = strtok(NULL, "\n");
    }

    return resumeObj;
}

int main() {
    char* resume = "John Doe,johndoe@email.com,1234567890,Software Engineer,ABC Company,5 years,Bachelor's in Computer Science,Python,Java";
    struct Resume* resumeObj = parseResume(resume);

    if (resumeObj!= NULL) {
        printf("Name: %s\n", resumeObj->name);
        printf("Email: %s\n", resumeObj->email);
        printf("Phone: %s\n", resumeObj->phone);
        printf("Job Title: %s\n", resumeObj->jobTitle);
        printf("Company: %s\n", resumeObj->company);
        printf("Experience: %s\n", resumeObj->experience);
        printf("Education: %s\n", resumeObj->education);
        printf("Skills: %s\n", resumeObj->skills);

        free(resumeObj->name);
        free(resumeObj->email);
        free(resumeObj->phone);
        free(resumeObj->jobTitle);
        free(resumeObj->company);
        free(resumeObj->experience);
        free(resumeObj->education);
        free(resumeObj->skills);
        free(resumeObj);
    }

    return 0;
}