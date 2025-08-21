//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_SIZE 100000
#define MAX_LINE_LENGTH 200

int main() {
    // Create a file with random data
    FILE *file = fopen("random_data.txt", "w");
    for (int i = 0; i < 100; i++) {
        fprintf(file, "This is line %d\n", i);
    }
    fclose(file);

    // Open the file again and read it line by line
    file = fopen("random_data.txt", "r");
    char line[MAX_LINE_LENGTH];
    int line_count = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        line_count++;
        printf("%d: %s\n", line_count, line);
    }
    fclose(file);

    // Delete the file
    remove("random_data.txt");

    // Generate a new file with random data
    srand(time(NULL));
    for (int i = 0; i < 100; i++) {
        char random_char = 'a' + (rand() % 26);
        fprintf(file, "%c", random_char);
    }
    fclose(file);

    // Check if the file is valid
    file = fopen("random_data.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open file\n");
        return 1;
    }
    fclose(file);

    // Print the file size
    file = fopen("random_data.txt", "r");
    long file_size = ftell(file);
    printf("File size: %ld\n", file_size);
    fclose(file);

    // Rename the file
    rename("random_data.txt", "renamed_file.txt");

    // Check if the file has been renamed
    file = fopen("renamed_file.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open renamed file\n");
        return 1;
    }
    fclose(file);

    // Delete the file again
    remove("renamed_file.txt");

    return 0;
}