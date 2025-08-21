//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256
#define FILENAME "retro_editor.txt"

void display_menu();
void create_file();
void read_file();
void write_to_file();
void append_to_file();

int main() {
    char choice;

    while (1) {
        display_menu();
        printf("Choose an option (1-5, q to quit): ");
        choice = getchar();
        getchar(); // to consume the newline character after entering choice

        switch (choice) {
            case '1':
                create_file();
                break;
            case '2':
                read_file();
                break;
            case '3':
                write_to_file();
                break;
            case '4':
                append_to_file();
                break;
            case '5':
                printf("Exiting the editor. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }
    return 0;
}

void display_menu() {
    printf("\n=========================\n");
    printf("     Retro Text Editor   \n");
    printf("=========================\n");
    printf("1. Create a new file\n");
    printf("2. Read from a file\n");
    printf("3. Write to a file\n");
    printf("4. Append to a file\n");
    printf("5. Quit\n");
    printf("=========================\n");
}

void create_file() {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        perror("Could not create file");
        return;
    }
    printf("File '%s' created successfully.\n", FILENAME);
    fclose(file);
}

void read_file() {
    char line[MAX_LINE_LENGTH];
    FILE *file = fopen(FILENAME, "r");
    
    if (file == NULL) {
        perror("Could not open file for reading");
        return;
    }
    
    printf("Contents of %s:\n", FILENAME);
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    
    fclose(file);
}

void write_to_file() {
    char input[MAX_LINE_LENGTH];
    FILE *file = fopen(FILENAME, "w");
    
    if (file == NULL) {
        perror("Could not open file for writing");
        return;
    }
    
    printf("Enter text to write to file (%s). Type 'exit' to stop:\n", FILENAME);
    while (1) {
        fgets(input, sizeof(input), stdin);
        if (strncmp(input, "exit", 4) == 0) {
            break;
        }
        fputs(input, file);
    }
    
    printf("Data written to %s successfully.\n", FILENAME);
    fclose(file);
}

void append_to_file() {
    char input[MAX_LINE_LENGTH];
    FILE *file = fopen(FILENAME, "a");
    
    if (file == NULL) {
        perror("Could not open file for appending");
        return;
    }
    
    printf("Enter text to append to file (%s). Type 'exit' to stop:\n", FILENAME);
    while (1) {
        fgets(input, sizeof(input), stdin);
        if (strncmp(input, "exit", 4) == 0) {
            break;
        }
        fputs(input, file);
    }
    
    printf("Data appended to %s successfully.\n", FILENAME);
    fclose(file);
}