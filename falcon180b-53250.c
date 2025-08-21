//Falcon-180B DATASET v1.0 Category: Database querying ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

struct record {
    char *name;
    char *email;
    int age;
};

struct record *query_database(char *filename, char *query_string) {
    FILE *fp;
    struct record *result = NULL;
    char line[MAX_LINE_LENGTH];
    char *token;
    int count = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return NULL;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        count++;
        if (count == 1) {
            // Skip header line
            continue;
        }
        token = strtok(line, ",");
        while (token!= NULL) {
            if (strcmp(token, query_string) == 0) {
                // Found match
                result = (struct record *)malloc(sizeof(struct record));
                result->name = strdup(line);
                token = strtok(NULL, ",");
                result->email = strdup(token);
                result->age = atoi(strtok(NULL, ","));
                break;
            }
            token = strtok(NULL, ",");
        }
    }

    fclose(fp);
    return result;
}

void print_record(struct record *record) {
    printf("Name: %s\nEmail: %s\nAge: %d\n", record->name, record->email, record->age);
}

int main() {
    char filename[] = "database.csv";
    char query_string[] = "John";

    struct record *result = query_database(filename, query_string);
    if (result!= NULL) {
        print_record(result);
    } else {
        printf("No record found.\n");
    }

    return 0;
}