//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Initialize the file system
int num_files = 0;
int num_dirs = 0;
struct file_info {
    char name[32];
    int size;
    struct file_info *next;
};
struct dir_info {
    char name[32];
    struct dir_info *parent;
    struct dir_info *child;
    struct file_info *file;
    struct dir_info *next;
};
struct dir_info *root_dir;

// Create a new file
int create_file(char *name, int size) {
    if (num_files >= 100) {
        printf("Error: Too many files open.\n");
        return -1;
    }
    struct file_info *new_file = (struct file_info *)malloc(sizeof(struct file_info));
    if (new_file == NULL) {
        printf("Error: Out of memory.\n");
        return -1;
    }
    strcpy(new_file->name, name);
    new_file->size = size;
    new_file->next = NULL;
    if (num_files == 0) {
        root_dir->file = new_file;
    } else {
        struct file_info *curr_file = root_dir->file;
        while (curr_file->next != NULL) {
            curr_file = curr_file->next;
        }
        curr_file->next = new_file;
    }
    num_files++;
    return 0;
}

// Create a new directory
int create_dir(char *name) {
    if (num_dirs >= 100) {
        printf("Error: Too many directories open.\n");
        return -1;
    }
    struct dir_info *new_dir = (struct dir_info *)malloc(sizeof(struct dir_info));
    if (new_dir == NULL) {
        printf("Error: Out of memory.\n");
        return -1;
    }
    strcpy(new_dir->name, name);
    new_dir->parent = NULL;
    new_dir->child = NULL;
    new_dir->file = NULL;
    new_dir->next = NULL;
    if (num_dirs == 0) {
        root_dir = new_dir;
    } else {
        struct dir_info *curr_dir = root_dir;
        while (curr_dir->next != NULL) {
            curr_dir = curr_dir->next;
        }
        curr_dir->next = new_dir;
    }
    num_dirs++;
    return 0;
}

// Delete a file
int delete_file(char *name) {
    if (num_files == 0) {
        printf("Error: No files open.\n");
        return -1;
    }
    struct file_info *curr_file = root_dir->file;
    struct file_info *prev_file = NULL;
    while (curr_file != NULL) {
        if (strcmp(curr_file->name, name) == 0) {
            if (prev_file == NULL) {
                root_dir->file = curr_file->next;
            } else {
                prev_file->next = curr_file->next;
            }
            free(curr_file);
            num_files--;
            return 0;
        }
        prev_file = curr_file;
        curr_file = curr_file->next;
    }
    printf("Error: File not found.\n");
    return -1;
}

// Delete a directory
int delete_dir(char *name) {
    if (num_dirs == 0) {
        printf("Error: No directories open.\n");
        return -1;
    }
    struct dir_info *curr_dir = root_dir;
    struct dir_info *prev_dir = NULL;
    while (curr_dir != NULL) {
        if (strcmp(curr_dir->name, name) == 0) {
            if (prev_dir == NULL) {
                root_dir = curr_dir->next;
            } else {
                prev_dir->next = curr_dir->next;
            }
            free(curr_dir);
            num_dirs--;
            return 0;
        }
        prev_dir = curr_dir;
        curr_dir = curr_dir->next;
    }
    printf("Error: Directory not found.\n");
    return -1;
}

// List the files in a directory
int list_dir(char *name) {
    if (num_dirs == 0) {
        printf("Error: No directories open.\n");
        return -1;
    }
    struct dir_info *curr_dir = root_dir;
    while (curr_dir != NULL) {
        if (strcmp(curr_dir->name, name) == 0) {
            struct file_info *curr_file = curr_dir->file;
            while (curr_file != NULL) {
                printf("%s\n", curr_file->name);
                curr_file = curr_file->next;
            }
            return 0;
        }
        curr_dir = curr_dir->next;
    }
    printf("Error: Directory not found.\n");
    return -1;
}

// Print the file system tree
int print_tree(struct dir_info *dir) {
    printf("%s\n", dir->name);
    struct file_info *curr_file = dir->file;
    while (curr_file != NULL) {
        printf("  %s\n", curr_file->name);
        curr_file = curr_file->next;
    }
    struct dir_info *curr_dir = dir->child;
    while (curr_dir != NULL) {
        print_tree(curr_dir);
        curr_dir = curr_dir->next;
    }
    return 0;
}

// Main function
int main() {
    // Create the root directory
    root_dir = (struct dir_info *)malloc(sizeof(struct dir_info));
    if (root_dir == NULL) {
        printf("Error: Out of memory.\n");
        return -1;
    }
    strcpy(root_dir->name, "/");
    root_dir->parent = NULL;
    root_dir->child = NULL;
    root_dir->file = NULL;
    root_dir->next = NULL;

    // Create a few files and directories
    create_file("file1.txt", 1024);
    create_file("file2.txt", 2048);
    create_dir("dir1");
    create_dir("dir2");

    // List the files in the root directory
    list_dir("/");

    // Print the file system tree
    print_tree(root_dir);

    // Cleanup
    delete_file("file1.txt");
    delete_file("file2.txt");
    delete_dir("dir1");
    delete_dir("dir2");
    free(root_dir);

    return 0;
}