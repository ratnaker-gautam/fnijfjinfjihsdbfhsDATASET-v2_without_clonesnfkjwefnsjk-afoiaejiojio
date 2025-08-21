//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

typedef struct {
    char *field[MAX_FIELDS];
    int field_count;
} CastleRecord;

void slay_memory(CastleRecord *record) {
    for (int i = 0; i < record->field_count; i++) {
        free(record->field[i]);
    }
    record->field_count = 0;
}

void read_csv(const char *filename) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    CastleRecord record;

    file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Alas! The file cannot be found!\n");
        exit(EXIT_FAILURE);
    }

    // We seek to read the record from the parchment
    while (fgets(line, sizeof(line), file)) {
        record.field_count = 0;
        char *token = strtok(line, ",");
        
        // Slice the fruits of our labor
        while (token != NULL && record.field_count < MAX_FIELDS) {
            record.field[record.field_count] = malloc(strlen(token) + 1);
            if (record.field[record.field_count] == NULL) {
                fprintf(stderr, "The memory of the realm grows thin!\n");
                fclose(file);
                exit(EXIT_FAILURE);
            }
            strcpy(record.field[record.field_count], token);
            token = strtok(NULL, ",");
            record.field_count++;
        }

        // Present the gathered fields
        printf("Behold the record:\n");
        for (int i = 0; i < record.field_count; i++) {
            printf("Field %d: %s\n", i + 1, record.field[i]);
        }
        printf("\n");

        // Dispose of the spoils of war
        slay_memory(&record);
    }

    fclose(file);
    printf("The parchment has been duly read, and all records laid bare.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Hark! You must provide the name of the CSV file to read!\n");
        return EXIT_FAILURE;
    }

    read_csv(argv[1]);
    return EXIT_SUCCESS;
}