//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define MAX_CONTENT 256

typedef struct {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
    int size;
    int is_used;
} File;

File file_system[MAX_FILES];

void initialize_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        file_system[i].is_used = 0;
    }
}

int create_file(const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_system[i].is_used) {
            strncpy(file_system[i].name, filename, MAX_FILENAME);
            file_system[i].is_used = 1;
            file_system[i].size = 0;
            printf("File '%s' created successfully!\n", filename);
            return i;
        }
    }
    printf("Error: File system is full!\n");
    return -1;
}

void write_file(int index, const char *content) {
    if (index < 0 || index >= MAX_FILES || !file_system[index].is_used) {
        printf("Error: Invalid file index!\n");
        return;
    }

    strncpy(file_system[index].content, content, MAX_CONTENT);
    file_system[index].size = strlen(content);
    printf("Content written to '%s'.\n", file_system[index].name);
}

void read_file(int index) {
    if (index < 0 || index >= MAX_FILES || !file_system[index].is_used) {
        printf("Error: Invalid file index!\n");
        return;
    }

    printf("Content of '%s':\n%s\n", file_system[index].name, file_system[index].content);
}

void delete_file(int index) {
    if (index < 0 || index >= MAX_FILES || !file_system[index].is_used) {
        printf("Error: Invalid file index!\n");
        return;
    }

    file_system[index].is_used = 0;
    printf("File '%s' deleted successfully!\n", file_system[index].name);
}

void list_files() {
    printf("Files in the system:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used) {
            printf("%d: %s (Size: %d bytes)\n", i, file_system[i].name, file_system[i].size);
        }
    }
}

int main() {
    int choice, index;
    char filename[MAX_FILENAME], content[MAX_CONTENT];

    initialize_file_system();

    while (1) {
        printf("\nFile System Menu:\n");
        printf("1. Create File\n");
        printf("2. Write to File\n");
        printf("3. Read File\n");
        printf("4. Delete File\n");
        printf("5. List Files\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                printf("Enter filename: ");
                fgets(filename, MAX_FILENAME, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline character
                create_file(filename);
                break;
            case 2:
                printf("Enter file index to write to: ");
                scanf("%d", &index);
                getchar(); // Consume newline
                printf("Enter content: ");
                fgets(content, MAX_CONTENT, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline character
                write_file(index, content);
                break;
            case 3:
                printf("Enter file index to read from: ");
                scanf("%d", &index);
                read_file(index);
                break;
            case 4:
                printf("Enter file index to delete: ");
                scanf("%d", &index);
                delete_file(index);
                break;
            case 5:
                list_files();
                break;
            case 6:
                printf("Exiting the file system simulation.\n");
                exit(0);
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}