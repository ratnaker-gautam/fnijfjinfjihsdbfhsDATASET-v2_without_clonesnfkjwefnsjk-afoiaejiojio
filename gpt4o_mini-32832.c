//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_FILES 100
#define MAX_NAME_LENGTH 256
#define MAX_SIZE_LENGTH 16

typedef struct {
    char name[MAX_NAME_LENGTH];
    char type[MAX_NAME_LENGTH];
    char size[MAX_SIZE_LENGTH];
    char created_at[MAX_NAME_LENGTH];
    char modified_at[MAX_NAME_LENGTH];
} FileMetadata;

void printMetadata(FileMetadata file) {
    printf("-------------------------------------------------\n");
    printf("File Name: %s\n", file.name);
    printf("File Type: %s\n", file.type);
    printf("File Size: %s\n", file.size);
    printf("Created At: %s\n", file.created_at);
    printf("Modified At: %s\n", file.modified_at);
    printf("-------------------------------------------------\n");
}

void extractMetadata(const char *fileName, FileMetadata *file) {
    // Dummy Data for Metadata Extraction
    strcpy(file->name, fileName);
    strcpy(file->type, "text/plain");
    strcpy(file->size, "1.2 KB");
    strcpy(file->created_at, "2023-01-01 10:00");
    strcpy(file->modified_at, "2023-10-01 12:00");
}

void populateFiles(FileMetadata files[], int *count) {
    FILE *fileList = fopen("file_list.txt", "r");
    
    if (!fileList) {
        fprintf(stderr, "Error: Could not open file_list.txt\n");
        exit(1);
    }

    char line[MAX_NAME_LENGTH];
    *count = 0;

    while (fgets(line, sizeof(line), fileList) && *count < MAX_FILES) {
        line[strcspn(line, "\n")] = 0;  // Remove the newline character
        extractMetadata(line, &files[*count]);
        (*count)++;
    }

    fclose(fileList);
}

void searchFileMetadata(const char *searchName, FileMetadata files[], int count) {
    int found = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(files[i].name, searchName) == 0) {
            printMetadata(files[i]);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("File '%s' not found!\n", searchName);
    }
}

void listAllMetadata(FileMetadata files[], int count) {
    for (int i = 0; i < count; i++) {
        printMetadata(files[i]);
    }
}

int main() {
    FileMetadata files[MAX_FILES];
    int fileCount = 0;
    int choice;
    char searchName[MAX_NAME_LENGTH];

    populateFiles(files, &fileCount);

    do {
        printf("=== Metadata Extractor ===\n");
        printf("1. List all files metadata\n");
        printf("2. Search file metadata\n");
        printf("3. Exit\n");
        printf("Please select an option: ");
        scanf("%d", &choice);
        getchar();  // Clear newline character from input buffer

        switch (choice) {
            case 1:
                listAllMetadata(files, fileCount);
                break;
            case 2:
                printf("Enter file name to search: ");
                fgets(searchName, sizeof(searchName), stdin);
                searchName[strcspn(searchName, "\n")] = 0;  // Remove newline character
                searchFileMetadata(searchName, files, fileCount);
                break;
            case 3:
                printf("Exiting the program...\n");
                break;
            default:
                printf("Invalid option, please try again.\n");
        }
        printf("\n");
    } while (choice != 3);

    return 0;
}