//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME_LENGTH 50
#define MAX_FILE_CONTENT_LENGTH 200

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];
    int is_used;
} File;

File file_system[MAX_FILES];

void initialize_filesystem() {
    for(int i = 0; i < MAX_FILES; i++) {
        file_system[i].is_used = 0; // Mark all files as unused
    }
}

void create_file() {
    char filename[MAX_FILENAME_LENGTH];
    printf("Enter the file name: ");
    scanf("%s", filename);

    for(int i = 0; i < MAX_FILES; i++) {
        if(file_system[i].is_used == 0) {
            strcpy(file_system[i].name, filename);
            file_system[i].is_used = 1;
            printf("File '%s' created successfully!\n", filename);
            return;
        }
    }
    printf("Error: File system is full!\n");
}

void list_files() {
    printf("Listing all files:\n");
    for(int i = 0; i < MAX_FILES; i++) {
        if(file_system[i].is_used) {
            printf(" - %s\n", file_system[i].name);
        }
    }
}

void write_to_file() {
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_FILE_CONTENT_LENGTH];
    printf("Enter the file name to write to: ");
    scanf("%s", filename);

    for(int i = 0; i < MAX_FILES; i++) {
        if(file_system[i].is_used && strcmp(file_system[i].name, filename) == 0) {
            printf("Enter content to write: ");
            getchar(); // Consume leftover newline
            fgets(content, MAX_FILE_CONTENT_LENGTH, stdin);
            strncpy(file_system[i].content, content, MAX_FILE_CONTENT_LENGTH);
            printf("Content written to file '%s'!\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found!\n", filename);
}

void read_file() {
    char filename[MAX_FILENAME_LENGTH];
    printf("Enter the file name to read: ");
    scanf("%s", filename);

    for(int i = 0; i < MAX_FILES; i++) {
        if(file_system[i].is_used && strcmp(file_system[i].name, filename) == 0) {
            printf("Content of file '%s':\n%s\n", filename, file_system[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found!\n", filename);
}

void delete_file() {
    char filename[MAX_FILENAME_LENGTH];
    printf("Enter the file name to delete: ");
    scanf("%s", filename);

    for(int i = 0; i < MAX_FILES; i++) {
        if(file_system[i].is_used && strcmp(file_system[i].name, filename) == 0) {
            file_system[i].is_used = 0;
            printf("File '%s' deleted successfully!\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found!\n", filename);
}

void display_menu() {
    printf("\nWelcome to the Mini File System Simulation!\n");
    printf("Choose an option:\n");
    printf("1. Create File\n");
    printf("2. List Files\n");
    printf("3. Write to File\n");
    printf("4. Read File\n");
    printf("5. Delete File\n");
    printf("6. Exit\n");
}

int main() {
    initialize_filesystem();
    int choice;

    while(1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                create_file();
                break;
            case 2:
                list_files();
                break;
            case 3:
                write_to_file();
                break;
            case 4:
                read_file();
                break;
            case 5:
                delete_file();
                break;
            case 6:
                printf("Exiting the program. Have a great day!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}