//Falcon-180B DATASET v1.0 Category: Error handling ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to handle errors
void handle_error(int error_code) {
    switch(error_code) {
        case 1:
            printf("Error: Invalid input!\n");
            break;
        case 2:
            printf("Error: Out of memory!\n");
            break;
        case 3:
            printf("Error: File not found!\n");
            break;
        default:
            printf("Error: Unknown error!\n");
            break;
    }
    exit(1);
}

// Function to read a file
void read_file(char* filename) {
    FILE* file = fopen(filename, "r");
    if(file == NULL) {
        handle_error(3);
    }
    char line[1024];
    while(fgets(line, sizeof(line), file)!= NULL) {
        printf("%s", line);
    }
    fclose(file);
}

// Function to get user input
int get_input(char* prompt) {
    printf("%s", prompt);
    char input[1024];
    if(fgets(input, sizeof(input), stdin) == NULL) {
        handle_error(1);
    }
    return atoi(input);
}

// Main function
int main() {
    char filename[1024];
    printf("Enter filename: ");
    get_input(filename);
    read_file(filename);
    return 0;
}