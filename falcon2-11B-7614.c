//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    FILE *fp;
    char buffer[256];
    char *field;
    int i, num_fields, num_rows;
    int row_num = 0;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", argv[1]);
        return 2;
    }

    // Read the header line and count the number of fields
    fgets(buffer, sizeof(buffer), fp);
    field = strtok(buffer, ",");
    num_fields = 0;
    while (field!= NULL) {
        num_fields++;
        field = strtok(NULL, ",");
    }

    // Read each row of data
    num_rows = 0;
    while (fgets(buffer, sizeof(buffer), fp)!= NULL) {
        field = strtok(buffer, ",");
        for (i = 0; i < num_fields; i++) {
            printf("%s,", field);
            field = strtok(NULL, ",");
        }
        printf("\n");
        num_rows++;
    }

    // Print the number of rows and fields
    printf("Read %d rows and %d fields\n", num_rows, num_fields);

    // Close the file
    fclose(fp);

    return 0;
}