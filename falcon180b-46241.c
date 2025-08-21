//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

// Struct to hold information about a person
typedef struct {
    char name[MAX_WORD_SIZE];
    char email[MAX_WORD_SIZE];
    char phone[MAX_WORD_SIZE];
    char address[MAX_LINE_SIZE];
} Person;

// Function to parse a line of text and extract the relevant information
Person parseLine(char* line) {
    Person person = { 0 };
    char* token = strtok(line, " \t\r\n");
    while (token!= NULL) {
        if (strcasecmp(token, "Name:") == 0) {
            strcpy(person.name, strtok(NULL, " \t\r\n"));
        } else if (strcasecmp(token, "Email:") == 0) {
            strcpy(person.email, strtok(NULL, " \t\r\n"));
        } else if (strcasecmp(token, "Phone:") == 0) {
            strcpy(person.phone, strtok(NULL, " \t\r\n"));
        } else if (strcasecmp(token, "Address:") == 0) {
            strcpy(person.address, strtok(NULL, " \t\r\n"));
        }
        token = strtok(NULL, " \t\r\n");
    }
    return person;
}

// Function to print the information about a person
void printPerson(Person person) {
    printf("Name: %s\n", person.name);
    printf("Email: %s\n", person.email);
    printf("Phone: %s\n", person.phone);
    printf("Address: %s\n", person.address);
}

// Function to read a file and parse each line
void parseFile(FILE* file) {
    char line[MAX_LINE_SIZE] = { 0 };
    Person person;
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        person = parseLine(line);
        printPerson(person);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }
    parseFile(file);
    fclose(file);
    return 0;
}