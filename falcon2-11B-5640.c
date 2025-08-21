//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main()
{
    // Open the file for reading
    FILE* fp = fopen("data.csv", "r");
    
    // Check if the file exists
    if (!fp) {
        fprintf(stderr, "Error opening file\n");
        return 1;
    }
    
    // Get the number of rows in the CSV
    int num_rows = 0;
    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        ++num_rows;
    }
    
    // Print out the column names
    printf("Column Names:\n");
    while (fgets(line, sizeof(line), fp)) {
        char* name = strtok(line, ",");
        printf("%s\n", name);
    }
    
    // Print out the data
    for (int i = 0; i < num_rows; ++i) {
        char line[1024];
        fgets(line, sizeof(line), fp);
        char* values[3];
        char* value;
        int j = 0;
        while ((value = strtok(line, ","))!= NULL) {
            values[j++] = value;
        }
        printf("%s ", values[0]);
        for (int k = 1; k < j; ++k) {
            printf("%s,", values[k]);
        }
        printf("\n");
    }
    
    // Close the file
    fclose(fp);
    return 0;
}