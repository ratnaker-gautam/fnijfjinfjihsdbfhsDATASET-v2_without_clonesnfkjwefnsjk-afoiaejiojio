//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define MAX_CONTENT 256

typedef struct File {
    char name[MAX_FILENAME];
    char content[MAX_CONTENT];
    int is_used;
} File;

File file_system[MAX_FILES];

void initialize_file_system() {
    for (int i = 0; i < MAX_FILES; ++i) {
        file_system[i].is_used = 0;
    }
}

void create_file(const char *filename) {
    for (int i = 0; i < MAX_FILES; ++i) {
        if (!file_system[i].is_used) {
            strncpy(file_system[i].name, filename, MAX_FILENAME);
            file_system[i].is_used = 1;
            printf("Elementary, my dear Watson! File '%s' has been created.\n", filename);
            return;
        }
    }
    printf("Alas! The file system is full, and I cannot create any more files.\n");
}

void write_file(const char *filename, const char *content) {
    for (int i = 0; i < MAX_FILES; ++i) {
        if (file_system[i].is_used && strcmp(file_system[i].name, filename) == 0) {
            strncpy(file_system[i].content, content, MAX_CONTENT);
            printf("Incredible! The contents of '%s' have been written down.\n", filename);
            return;
        }
    }
    printf("The file '%s' does not exist, my dear Watson.\n", filename);
}

void read_file(const char *filename) {
    for (int i = 0; i < MAX_FILES; ++i) {
        if (file_system[i].is_used && strcmp(file_system[i].name, filename) == 0) {
            printf("Ah, a glimpse into '%s': %s\n", filename, file_system[i].content);
            return;
        }
    }
    printf("The file '%s' is but a figment of our imaginations!\n", filename);
}

void delete_file(const char *filename) {
    for (int i = 0; i < MAX_FILES; ++i) {
        if (file_system[i].is_used && strcmp(file_system[i].name, filename) == 0) {
            file_system[i].is_used = 0;
            printf("The curtains have fallen on '%s'. It has been deleted!\n", filename);
            return;
        }
    }
    printf("Much like a ghost, the file '%s' cannot be found!\n", filename);
}

void list_files() {
    printf("A myriad of files, yet a few remain:\n");
    for (int i = 0; i < MAX_FILES; ++i) {
        if (file_system[i].is_used) {
            printf("- %s\n", file_system[i].name);
        }
    }
}

int main() {
    initialize_file_system();
    
    while (1) {
        char command[100];
        printf("\nEnter command (create, write, read, delete, list, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character from input
        
        if (strcmp(command, "exit") == 0) {
            printf("Farewell, dear Watson. Until we meet again!\n");
            break;
        } else if (strcmp(command, "list") == 0) {
            list_files();
        } else {
            char filename[MAX_FILENAME];
            char content[MAX_CONTENT];
            if (strncmp(command, "create ", 7) == 0) {
                sscanf(command + 7, "%s", filename);
                create_file(filename);
            } else if (strncmp(command, "write ", 6) == 0) {
                sscanf(command + 6, "%s %[^\n]", filename, content);
                write_file(filename, content);
            } else if (strncmp(command, "read ", 5) == 0) {
                sscanf(command + 5, "%s", filename);
                read_file(filename);
            } else if (strncmp(command, "delete ", 7) == 0) {
                sscanf(command + 7, "%s", filename);
                delete_file(filename);
            } else {
                printf("What an odd command! Perhaps you should be more precise.\n");
            }
        }
    }

    return 0;
}