//MISTRAL-7B DATASET v1.0 Category: Building a CSV Reader ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FIELDS 10
#define MAX_FIELD_LEN 50
#define MAX_CSV_LEN 1024

typedef struct {
    char name[MAX_FIELD_LEN];
    int value;
} Field;

typedef struct {
    int num_fields;
    Field fields[MAX_FIELDS];
} Record;

void parse_field(char *token, Field *field) {
    int len = strlen(token);
    if (len > 0 && (isdigit(*token) || *token == '-')) {
        field->value = atoi(token);
        strcpy(field->name, "");
    } else {
        strncpy(field->name, token, len > MAX_FIELD_LEN ? MAX_FIELD_LEN - 1 : len);
        field->name[MAX_FIELD_LEN - 1] = '\0';
    }
}

int read_csv(FILE *fp, Record *record) {
    int i = 0;
    char line[MAX_CSV_LEN];
    char *token;

    if (fgets(line, MAX_CSV_LEN, fp) == NULL) return 0;

    record->num_fields = 0;
    char *field_start = line;

    while (1) {
        token = strtok(field_start, ",");
        if (token == NULL) break;

        parse_field(token, &record->fields[i]);
        i++;

        if (record->num_fields >= MAX_FIELDS) {
            printf("Error: too many fields in record\n");
            return -1;
        }

        field_start = NULL;
    }

    if (record->num_fields < i) record->num_fields = i;
    return 1;
}

int main() {
    FILE *fp;
    Record record;

    fp = fopen("data.csv", "r");
    if (fp == NULL) {
        printf("Error: could not open file data.csv\n");
        return 1;
    }

    while (read_csv(fp, &record) > 0) {
        printf("Record:");
        for (int i = 0; i < record.num_fields; i++) {
            printf("\nField %d:", i + 1);
            printf("\nName: %s", record.fields[i].name);
            printf("\nValue: %d", record.fields[i].value);
        }
    }

    fclose(fp);
    return 0;
}