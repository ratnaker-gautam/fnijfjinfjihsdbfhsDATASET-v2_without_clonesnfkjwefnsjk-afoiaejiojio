//Falcon-180B DATASET v1.0 Category: File handling ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 1000

struct record {
    int id;
    double value;
};

int main() {
    FILE *file;
    struct record data[MAX_SIZE];
    int count = 0;

    // Open file for writing
    file = fopen("data.txt", "w");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Write header
    fprintf(file, "ID\tVALUE\n");

    // Generate random data
    for (int i = 0; i < MAX_SIZE; i++) {
        data[i].id = i;
        data[i].value = rand() % 100;
    }

    // Write data to file
    for (int i = 0; i < MAX_SIZE; i++) {
        fprintf(file, "%d\t%.2f\n", data[i].id, data[i].value);
    }

    // Close file
    fclose(file);

    // Open file for reading
    file = fopen("data.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read data from file
    while (fscanf(file, "%d\t%lf", &data[count].id, &data[count].value)!= EOF) {
        count++;
    }

    // Close file
    fclose(file);

    // Sort data by value
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (data[j].value < data[i].value) {
                struct record temp = data[i];
                data[i] = data[j];
                data[j] = temp;
            }
        }
    }

    // Print sorted data
    printf("Sorted Data:\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%.2f\n", data[i].id, data[i].value);
    }

    return 0;
}