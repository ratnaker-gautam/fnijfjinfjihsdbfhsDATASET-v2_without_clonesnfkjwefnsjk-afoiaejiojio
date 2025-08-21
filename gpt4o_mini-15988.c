//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define FILENAME_LENGTH 50
#define FILE_CONTENT_LENGTH 256

typedef struct {
    char name[FILENAME_LENGTH];
    char content[FILE_CONTENT_LENGTH];
    int in_use;
} File;

File file_system[MAX_FILES];

// Function declarations
void initialize_file_system();
void create_file();
void delete_file();
void read_file();
void write_file();
void display_menu();
int find_file_index(const char *name);

int main() {
    initialize_file_system();
    
    int choice;
    while (1) {
        display_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_file();
                break;
            case 2:
                delete_file();
                break;
            case 3:
                write_file();
                break;
            case 4:
                read_file();
                break;
            case 5:
                printf("Exiting the magical file system... Goodbye!\n");
                exit(0);
            default:
                printf("Surprise! That's not a valid option. Try again!\n");
        }
    }
    return 0;
}

void initialize_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        file_system[i].in_use = 0;
    }
}

void create_file() {
    char name[FILENAME_LENGTH];
    printf("Enter the name of the new file: ");
    scanf("%s", name);

    int index = find_file_index(name);
    if (index != -1) {
        printf("Oh no! The file '%s' already exists!\n", name);
        return;
    }

    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_system[i].in_use) {
            strncpy(file_system[i].name, name, FILENAME_LENGTH);
            file_system[i].in_use = 1;
            printf("🎉 Surprise! File '%s' created successfully!\n", name);
            return;
        }
    }

    printf("🚨 The file system is full! Cannot create more files!\n");
}

void delete_file() {
    char name[FILENAME_LENGTH];
    printf("Enter the name of the file to delete: ");
    scanf("%s", name);

    int index = find_file_index(name);
    if (index == -1) {
        printf("Oops! No such file named '%s' found!\n", name);
        return;
    }

    file_system[index].in_use = 0;
    printf("🎈 Surprise! File '%s' deleted successfully!\n", name);
}

void write_file() {
    char name[FILENAME_LENGTH];
    printf("Enter the name of the file to write to: ");
    scanf("%s", name);

    int index = find_file_index(name);
    if (index == -1) {
        printf("Uh-oh! No such file named '%s' to write to!\n", name);
        return;
    }

    printf("Enter the content to write: ");
    getchar(); // clear the buffer
    fgets(file_system[index].content, FILE_CONTENT_LENGTH, stdin);
    printf("💡 Surprise! Content written to file '%s'!\n", name);
}

void read_file() {
    char name[FILENAME_LENGTH];
    printf("Enter the name of the file to read: ");
    scanf("%s", name);

    int index = find_file_index(name);
    if (index == -1) {
        printf("😱 No such file named '%s' found!\n", name);
        return;
    }

    printf("File '%s' reads:\n%s", name, file_system[index].content);
}

void display_menu() {
    printf("\n=== Magical File System Menu ===\n");
    printf("1. Create a file\n");
    printf("2. Delete a file\n");
    printf("3. Write to a file\n");
    printf("4. Read from a file\n");
    printf("5. Exit\n");
}

int find_file_index(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].in_use && strcmp(file_system[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // File not found
}