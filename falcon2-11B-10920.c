//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct file_info {
    char name[255];
    int size;
    int block_size;
    int num_blocks;
    struct file_info *next;
} FileInfo;

int main() {
    FileInfo *root = NULL;
    FileInfo *current = NULL;
    char command[255];

    printf("Welcome to the Post-Apocalyptic File System!n");
    printf("What would you like to do? [create, delete, list, quit]\n");
    fgets(command, sizeof(command), stdin);

    while (strcmp(command, "quit")!= 0) {
        if (strcmp(command, "create") == 0) {
            printf("Enter the name of the file: ");
            fgets(command, sizeof(command), stdin);
            if (strlen(command) > 0) {
                FileInfo *new_file = malloc(sizeof(FileInfo));
                strcpy(new_file->name, command);
                new_file->size = 0;
                new_file->block_size = 1024;
                new_file->num_blocks = 0;
                new_file->next = NULL;
                if (root == NULL) {
                    root = new_file;
                } else {
                    current = root;
                    while (current->next!= NULL) {
                        current = current->next;
                    }
                    current->next = new_file;
                }
            } else {
                printf("Invalid file name.\n");
            }
        } else if (strcmp(command, "delete") == 0) {
            printf("Enter the name of the file: ");
            fgets(command, sizeof(command), stdin);
            if (strlen(command) > 0) {
                FileInfo *to_delete = NULL;
                FileInfo *current = root;
                while (current!= NULL) {
                    if (strcmp(current->name, command) == 0) {
                        to_delete = current;
                        break;
                    }
                    current = current->next;
                }
                if (to_delete!= NULL) {
                    if (to_delete == root) {
                        root = to_delete->next;
                    } else {
                        current = root;
                        while (current->next!= to_delete) {
                            current = current->next;
                        }
                        current->next = to_delete->next;
                    }
                    free(to_delete);
                } else {
                    printf("File not found.\n");
                }
            } else {
                printf("Invalid file name.\n");
            }
        } else if (strcmp(command, "list") == 0) {
            if (root!= NULL) {
                printf("File List:\n");
                FileInfo *current = root;
                while (current!= NULL) {
                    printf("%s (%d bytes, %d blocks)\n", current->name, current->size, current->num_blocks);
                    current = current->next;
                }
            } else {
                printf("File system is empty.\n");
            }
        } else {
            printf("Invalid command.\n");
        }
        printf("What would you like to do? [create, delete, list, quit]\n");
        fgets(command, sizeof(command), stdin);
    }
    return 0;
}