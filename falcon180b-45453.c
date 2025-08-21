//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 30
#define MAX_LINE_LENGTH 1000

typedef struct {
    char name[MAX_WORD_LENGTH];
    char email[MAX_WORD_LENGTH];
    char phone[MAX_WORD_LENGTH];
} Person;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    Person person;
    int count = 0;

    if (argc!= 2) {
        printf("Usage: %s [filename]\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, " \t\n\r");
        while (token!= NULL) {
            if (count == 0) {
                strcpy(person.name, token);
            } else if (count == 1) {
                strcpy(person.email, token);
            } else if (count == 2) {
                strcpy(person.phone, token);
            }
            count++;
            token = strtok(NULL, " \t\n\r");
        }
        if (count == 3) {
            printf("Name: %s\nEmail: %s\nPhone: %s\n\n", person.name, person.email, person.phone);
            count = 0;
        }
    }

    fclose(file);
    return 0;
}