//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to insert a record into the database
void insert_record(char *record) {
    FILE *fp = fopen("database.txt", "a");
    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }
    fprintf(fp, "%s\n", record);
    fclose(fp);
}

// Function to search for a record in the database
char *search_record(char *keyword) {
    FILE *fp = fopen("database.txt", "r");
    char record[100];
    char *result = NULL;
    if (fp == NULL) {
        printf("Error opening file\n");
        return NULL;
    }
    while (fscanf(fp, "%s", record)!= EOF) {
        if (strcmp(record, keyword) == 0) {
            result = strdup(record);
            break;
        }
    }
    fclose(fp);
    return result;
}

// Function to delete a record from the database
void delete_record(char *record) {
    FILE *fp = fopen("database.txt", "r+");
    char buffer[100];
    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }
    while (fscanf(fp, "%s", buffer)!= EOF) {
        if (strcmp(buffer, record) == 0) {
            fprintf(fp, "%s\n", "");
            break;
        }
    }
    fclose(fp);
}

// Function to update a record in the database
void update_record(char *record, char *new_record) {
    FILE *fp = fopen("database.txt", "r+");
    char buffer[100];
    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }
    while (fscanf(fp, "%s", buffer)!= EOF) {
        if (strcmp(buffer, record) == 0) {
            fprintf(fp, "%s\n", new_record);
            break;
        }
    }
    fclose(fp);
}

int main() {
    char record[100];
    while (1) {
        printf("Enter record (or 'q' to quit): ");
        fgets(record, 100, stdin);
        if (strcmp(record, "q") == 0) {
            break;
        }
        insert_record(record);
    }
    return 0;
}