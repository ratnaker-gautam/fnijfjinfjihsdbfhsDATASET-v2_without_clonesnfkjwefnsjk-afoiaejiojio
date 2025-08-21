//Falcon-180B DATASET v1.0 Category: Database querying ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 10
#define MAX_FIELD_SIZE 50

typedef struct {
    char *field[MAX_FIELDS];
    int num_fields;
} Record;

Record records[MAX_RECORDS];
int num_records = 0;

void add_record(char *line) {
    int i = 0;
    char *token = strtok(line, ",");
    while (token!= NULL && i < MAX_FIELDS) {
        records[num_records].field[i] = strdup(token);
        i++;
        token = strtok(NULL, ",");
    }
    records[num_records].num_fields = i;
    num_records++;
}

void print_record(int index) {
    int i;
    for (i = 0; i < records[index].num_fields; i++) {
        printf("%s ", records[index].field[i]);
    }
    printf("\n");
}

int main() {
    FILE *fp;
    char line[MAX_FIELD_SIZE];
    fp = fopen("database.csv", "r");
    if (fp == NULL) {
        printf("Error opening database file.\n");
        exit(1);
    }
    while (fgets(line, MAX_FIELD_SIZE, fp)!= NULL) {
        add_record(line);
    }
    fclose(fp);

    int choice;
    while (1) {
        printf("Enter your choice:\n");
        printf("1. Print all records\n");
        printf("2. Print records with a specific field value\n");
        printf("3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            printf("All records:\n");
            for (int i = 0; i < num_records; i++) {
                print_record(i);
            }
            break;
        case 2:
            printf("Enter field value: ");
            char value[MAX_FIELD_SIZE];
            scanf("%s", value);
            int count = 0;
            for (int i = 0; i < num_records; i++) {
                int j;
                for (j = 0; j < records[i].num_fields; j++) {
                    if (strcmp(records[i].field[j], value) == 0) {
                        print_record(i);
                        count++;
                        break;
                    }
                }
            }
            if (count == 0) {
                printf("No records found.\n");
            }
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}