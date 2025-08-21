//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define MAX_DATA_SIZE 1000000

struct Data {
    int size;
    char data[MAX_DATA_SIZE];
};

int main() {
    FILE *file;
    struct Data data;

    // Open the file for reading
    file = fopen("data.txt", "r");
    if (file == NULL) {
        printf("Error: Cannot open file.\n");
        exit(1);
    }

    // Read the data from the file
    fread(&data, sizeof(struct Data), 1, file);

    // Close the file
    fclose(file);

    // Print the data
    printf("Data size: %d\n", data.size);
    printf("Data:\n");
    for (int i = 0; i < data.size; i++) {
        printf("%c", data.data[i]);
    }
    printf("\n");

    // Write the data to a new file
    file = fopen("recovery.txt", "w");
    if (file == NULL) {
        printf("Error: Cannot create file.\n");
        exit(1);
    }

    fwrite(&data, sizeof(struct Data), 1, file);

    fclose(file);

    printf("Data successfully recovered and written to recovery.txt.\n");

    return 0;
}