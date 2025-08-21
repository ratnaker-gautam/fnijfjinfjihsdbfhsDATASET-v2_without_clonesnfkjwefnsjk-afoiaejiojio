//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_ADDRESS_LEN 100
#define MAX_PHONE_LEN 15

typedef struct {
    char name[MAX_NAME_LEN];
    char address[MAX_ADDRESS_LEN];
    char phone[MAX_PHONE_LEN];
} Person;

void create_table(FILE* fp) {
    fprintf(fp, "CREATE TABLE IF NOT EXISTS people (");
    fprintf(fp, "id INTEGER PRIMARY KEY,");
    fprintf(fp, "name TEXT,");
    fprintf(fp, "address TEXT,");
    fprintf(fp, "phone TEXT);");
}

void insert_person(FILE* fp, const char* name, const char* address, const char* phone) {
    char query[256];
    snprintf(query, sizeof(query), "INSERT INTO people (name, address, phone) VALUES ('%s', '%s', '%s');", name, address, phone);
    fprintf(fp, "%s", query);
}

void select_all_people(FILE* fp) {
    char query[64];
    snprintf(query, sizeof(query), "SELECT * FROM people;");
    fprintf(fp, "%s", query);
}

void execute_sql_script(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening SQL script file.\n");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        fprintf(stdout, "%s", line);
    }

    fclose(fp);
}

int main() {
    Person romeo = {"Romeo Montague", "Verona", "555-1234"};
    Person juliet = {"Juliet Capulet", "Verona", "555-5678"};

    char filename[64];
    snprintf(filename, sizeof(filename), "romeo_and_juliet.sql");

    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error creating SQL script file.\n");
        exit(1);
    }

    create_table(fp);
    insert_person(fp, romeo.name, romeo.address, romeo.phone);
    insert_person(fp, juliet.name, juliet.address, juliet.phone);
    select_all_people(fp);

    fclose(fp);

    execute_sql_script(filename);

    return 0;
}