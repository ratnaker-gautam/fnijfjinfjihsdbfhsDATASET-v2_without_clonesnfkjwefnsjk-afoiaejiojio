//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a field in the resume
#define MAX_FIELD_LENGTH 100

// Define the maximum number of fields in the resume
#define MAX_FIELDS 10

// Define the maximum length of a word in the resume
#define MAX_WORD_LENGTH 50

// Define the structure for a field in the resume
typedef struct {
    char field[MAX_FIELD_LENGTH];
    char value[MAX_FIELD_LENGTH];
} Field;

// Define the structure for the resume
typedef struct {
    int numFields;
    Field fields[MAX_FIELDS];
} Resume;

// Function to split a string into words
void split(char* str, char words[][MAX_WORD_LENGTH]) {
    char* token = strtok(str, " ");
    int i = 0;

    while (token!= NULL) {
        strncpy(words[i], token, MAX_WORD_LENGTH);
        i++;

        if (i >= MAX_FIELDS) {
            break;
        }

        token = strtok(NULL, " ");
    }
}

// Function to parse a line of the resume
void parseLine(char* line, Resume* resume) {
    char words[MAX_FIELDS][MAX_WORD_LENGTH];
    int i = 0;

    split(line, words);

    for (int j = 0; j < i; j++) {
        strncpy(resume->fields[j].field, words[j], MAX_FIELD_LENGTH);
        strncpy(resume->fields[j].value, words[i], MAX_FIELD_LENGTH);
        resume->fields[j].value[strcspn(resume->fields[j].value, ":")] = '\0';
        resume->numFields++;
    }
}

// Function to print the resume
void printResume(Resume* resume) {
    printf("Name: %s\n", resume->fields[0].value);
    printf("Email: %s\n", resume->fields[1].value);
    printf("Phone: %s\n", resume->fields[2].value);
    printf("Address: %s\n", resume->fields[3].value);

    if (resume->numFields > 4) {
        printf("Skills:\n");
        for (int i = 4; i < resume->numFields; i++) {
            printf("\t%s\n", resume->fields[i].value);
        }
    }
}

int main() {
    char line[MAX_FIELD_LENGTH];
    Resume resume;

    printf("Enter your name:\n");
    fgets(line, MAX_FIELD_LENGTH, stdin);
    parseLine(line, &resume);

    printf("Enter your email:\n");
    fgets(line, MAX_FIELD_LENGTH, stdin);
    parseLine(line, &resume);

    printf("Enter your phone number:\n");
    fgets(line, MAX_FIELD_LENGTH, stdin);
    parseLine(line, &resume);

    printf("Enter your address:\n");
    fgets(line, MAX_FIELD_LENGTH, stdin);
    parseLine(line, &resume);

    printf("Enter your skills (separated by spaces):\n");
    fgets(line, MAX_FIELD_LENGTH, stdin);
    parseLine(line, &resume);

    printResume(&resume);

    return 0;
}