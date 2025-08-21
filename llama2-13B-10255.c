//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to read a file and print its contents
void read_file(const char *file_name) {
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Oh my gosh! I can't open the file %s! \n", file_name);
        return;
    }
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("Surprise! The file contents are: %s\n", buffer);
    }
    fclose(file);
}

// Function to write a file and print its contents
void write_file(const char *file_name) {
    FILE *file = fopen(file_name, "w");
    if (file == NULL) {
        printf("Oh my gosh! I can't open the file %s for writing! \n", file_name);
        return;
    }
    char buffer[1024];
    gets(buffer); // Ask the user for input
    fputs(buffer, file);
    fclose(file);
}

int main() {
    // Read a file and print its contents
    read_file("surprise.txt");

    // Write a file and print its contents
    write_file("new_surprise.txt");

    // Open a file in append mode and print its contents
    FILE *file = fopen("append_surprise.txt", "a");
    if (file == NULL) {
        printf("Oh my gosh! I can't open the file %s for appending! \n", "append_surprise.txt");
        return;
    }
    char buffer[1024];
    gets(buffer); // Ask the user for input
    fputs(buffer, file);
    fclose(file);

    // Open a file in read-write mode and print its contents
    file = fopen("rw_surprise.txt", "r+");
    if (file == NULL) {
        printf("Oh my gosh! I can't open the file %s for read-write! \n", "rw_surprise.txt");
        return;
    }
    char buffer2[1024];
    fgets(buffer2, sizeof(buffer2), file);
    printf("The contents of the file are: %s\n", buffer2);
    fclose(file);

    return 0;
}