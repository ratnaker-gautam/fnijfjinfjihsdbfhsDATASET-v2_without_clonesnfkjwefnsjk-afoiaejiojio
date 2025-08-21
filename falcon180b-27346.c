//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_SIZE 50

typedef struct {
    char *fields[MAX_FIELD_SIZE];
    int num_fields;
} Record;

Record records[MAX_RECORDS];
int num_records = 0;

void add_record(char *line) {
    int i = 0;
    char *token = strtok(line, ",");
    while (token!= NULL) {
        records[num_records].fields[i] = strdup(token);
        i++;
        token = strtok(NULL, ",");
    }
    records[num_records].num_fields = i;
    num_records++;
}

void print_record(int index) {
    int i;
    for (i = 0; i < records[index].num_fields; i++) {
        printf("%s ", records[index].fields[i]);
    }
    printf("\n");
}

void search_records(char *key) {
    int i;
    for (i = 0; i < num_records; i++) {
        int j;
        for (j = 0; j < records[i].num_fields; j++) {
            if (strcmp(records[i].fields[j], key) == 0) {
                print_record(i);
            }
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_FIELD_SIZE];
    file = fopen("database.csv", "r");
    if (file == NULL) {
        printf("Error: could not open database file.\n");
        exit(1);
    }
    while (fgets(line, MAX_FIELD_SIZE, file)!= NULL) {
        add_record(line);
    }
    fclose(file);

    char search_key[MAX_FIELD_SIZE];
    printf("Enter search key: ");
    scanf("%s", search_key);
    search_records(search_key);

    return 0;
}