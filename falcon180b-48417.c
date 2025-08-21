//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
    char* name;
    char* address;
    char* phone;
    char* email;
    char* education;
    char* experience;
} Resume;

Resume* createResume() {
    Resume* resume = (Resume*) malloc(sizeof(Resume));
    if (resume == NULL) {
        printf("Memory error\n");
        exit(1);
    }
    resume->name = NULL;
    resume->address = NULL;
    resume->phone = NULL;
    resume->email = NULL;
    resume->education = NULL;
    resume->experience = NULL;
    return resume;
}

void destroyResume(Resume* resume) {
    free(resume->name);
    free(resume->address);
    free(resume->phone);
    free(resume->email);
    free(resume->education);
    free(resume->experience);
    free(resume);
}

void setName(Resume* resume, char* name) {
    resume->name = strdup(name);
}

void setAddress(Resume* resume, char* address) {
    resume->address = strdup(address);
}

void setPhone(Resume* resume, char* phone) {
    resume->phone = strdup(phone);
}

void setEmail(Resume* resume, char* email) {
    resume->email = strdup(email);
}

void setEducation(Resume* resume, char* education) {
    resume->education = strdup(education);
}

void setExperience(Resume* resume, char* experience) {
    resume->experience = strdup(experience);
}

char* getName(Resume* resume) {
    return resume->name;
}

char* getAddress(Resume* resume) {
    return resume->address;
}

char* getPhone(Resume* resume) {
    return resume->phone;
}

char* getEmail(Resume* resume) {
    return resume->email;
}

char* getEducation(Resume* resume) {
    return resume->education;
}

char* getExperience(Resume* resume) {
    return resume->experience;
}

int main() {
    Resume* resume = createResume();
    setName(resume, "John Doe");
    setAddress(resume, "123 Main St.");
    setPhone(resume, "(123) 456-7890");
    setEmail(resume, "johndoe@email.com");
    setEducation(resume, "Bachelor's degree in Computer Science");
    setExperience(resume, "5 years of experience in software development");

    printf("Name: %s\n", getName(resume));
    printf("Address: %s\n", getAddress(resume));
    printf("Phone: %s\n", getPhone(resume));
    printf("Email: %s\n", getEmail(resume));
    printf("Education: %s\n", getEducation(resume));
    printf("Experience: %s\n", getExperience(resume));

    destroyResume(resume);
    return 0;
}