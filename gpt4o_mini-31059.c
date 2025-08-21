//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function to read a line from the file and split it into fields
int read_csv_line(FILE *file, char fields[MAX_FIELDS][MAX_LINE_LENGTH]) {
    char line[MAX_LINE_LENGTH];
    if (fgets(line, sizeof(line), file) == NULL)
        return 0; // End of file reached

    int field_count = 0;
    char *token = strtok(line, ",\n");
    
    while (token != NULL && field_count < MAX_FIELDS) {
        strncpy(fields[field_count], token, MAX_LINE_LENGTH);
        fields[field_count][MAX_LINE_LENGTH - 1] = '\0'; // Ensure null-terminated
        field_count++;
        token = strtok(NULL, ",\n");
    }
    return field_count;
}

// The main function of the puzzling CSV Reader
int main(int argc, char *argv[]) {
    // A rare curiosity: no CSV file provided
    if (argc < 2) {
        printf("Mystery ahead! Which CSV to unravel? Usage: %s <file.csv>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error unveiling the treasure! Cannot open file: %s\n", argv[1]);
        return 1;
    }

    char fields[MAX_FIELDS][MAX_LINE_LENGTH];
    int field_count, row_count = 0;

    printf("Reading the enchanted CSV: %s\n", argv[1]);
    
    // While the spell of reading is strong,
    while ((field_count = read_csv_line(file, fields)) > 0) {
        row_count++;
        
        // Every glittering gem in the row
        printf("Row %d: ", row_count);
        for (int i = 0; i < field_count; i++) {
            printf("[%s]", fields[i]);
            if (i < field_count - 1) {
                printf(" -> ");
            }
        }
        printf("\n");
    }

    // The final enchantment - closing the gate
    fclose(file);
    printf("The saga of the CSV has concluded. %d rows read.\n", row_count);
    
    return 0;
}