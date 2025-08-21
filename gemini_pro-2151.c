//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Data structures
typedef struct File {
    char* name;
    char* data;
    int size;
} File;

typedef struct Directory {
    char* name;
    struct Directory** subdirectories;
    int num_subdirectories;
    struct File** files;
    int num_files;
} Directory;

// Function prototypes
Directory* create_directory(char* name);
void add_file_to_directory(Directory* directory, File* file);
void add_subdirectory_to_directory(Directory* directory, Directory* subdirectory);
void print_directory(Directory* directory, int depth);
void recover_data(Directory* directory, FILE* output_file);
void free_directory(Directory* directory);

// Main function
int main() {
    // Create a root directory
    Directory* root_directory = create_directory("/");

    // Add some files and subdirectories to the root directory
    File* file1 = malloc(sizeof(File));
    file1->name = "file1.txt";
    file1->data = "This is the first file.";
    file1->size = strlen(file1->data);
    add_file_to_directory(root_directory, file1);

    File* file2 = malloc(sizeof(File));
    file2->name = "file2.txt";
    file2->data = "This is the second file.";
    file2->size = strlen(file2->data);
    add_file_to_directory(root_directory, file2);

    Directory* subdirectory1 = create_directory("subdirectory1");
    add_subdirectory_to_directory(root_directory, subdirectory1);

    File* file3 = malloc(sizeof(File));
    file3->name = "file3.txt";
    file3->data = "This is the third file.";
    file3->size = strlen(file3->data);
    add_file_to_directory(subdirectory1, file3);

    // Print the directory structure
    print_directory(root_directory, 0);

    // Recover the data from the directory structure
    FILE* output_file = fopen("recovered_data.txt", "w");
    recover_data(root_directory, output_file);
    fclose(output_file);

    // Free the directory structure
    free_directory(root_directory);

    return 0;
}

// Function definitions
Directory* create_directory(char* name) {
    Directory* directory = malloc(sizeof(Directory));
    directory->name = name;
    directory->subdirectories = NULL;
    directory->num_subdirectories = 0;
    directory->files = NULL;
    directory->num_files = 0;
    return directory;
}

void add_file_to_directory(Directory* directory, File* file) {
    directory->files = realloc(directory->files, (directory->num_files + 1) * sizeof(File*));
    directory->files[directory->num_files] = file;
    directory->num_files++;
}

void add_subdirectory_to_directory(Directory* directory, Directory* subdirectory) {
    directory->subdirectories = realloc(directory->subdirectories, (directory->num_subdirectories + 1) * sizeof(Directory*));
    directory->subdirectories[directory->num_subdirectories] = subdirectory;
    directory->num_subdirectories++;
}

void print_directory(Directory* directory, int depth) {
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("%s\n", directory->name);
    for (int i = 0; i < directory->num_files; i++) {
        for (int j = 0; j < depth + 1; j++) {
            printf("  ");
        }
        printf("%s\n", directory->files[i]->name);
    }
    for (int i = 0; i < directory->num_subdirectories; i++) {
        print_directory(directory->subdirectories[i], depth + 1);
    }
}

void recover_data(Directory* directory, FILE* output_file) {
    for (int i = 0; i < directory->num_files; i++) {
        fprintf(output_file, "%s\n", directory->files[i]->data);
    }
    for (int i = 0; i < directory->num_subdirectories; i++) {
        recover_data(directory->subdirectories[i], output_file);
    }
}

void free_directory(Directory* directory) {
    for (int i = 0; i < directory->num_files; i++) {
        free(directory->files[i]);
    }
    free(directory->files);
    for (int i = 0; i < directory->num_subdirectories; i++) {
        free_directory(directory->subdirectories[i]);
    }
    free(directory->subdirectories);
    free(directory);
}