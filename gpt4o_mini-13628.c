//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of files
#define MAX_FILES 100
#define FILENAME_LEN 256
#define BACKUP_DIR "BackupVault/"

// Structure to hold file information
typedef struct {
    char name[FILENAME_LEN];
    time_t last_modified;
} File;

// Global file list
File file_list[MAX_FILES];
int file_count = 0;

// Function to simulate apocalypse delay
void apocalypse_wait() {
    printf("The world has crumbled into chaos...\n");
    printf("Starting backup in a moment...\n");
    sleep(3); // Simulate a delay for effect
}

// Function to create a backup directory
void create_backup_directory() {
    char command[300];
    sprintf(command, "mkdir -p %s", BACKUP_DIR);
    system(command);
}

// Function to add a file to the backup list
void register_file(const char *filename) {
    if (file_count < MAX_FILES) {
        strncpy(file_list[file_count].name, filename, FILENAME_LEN);
        file_list[file_count].last_modified = time(NULL);
        file_count++;
    } else {
        printf("Backup list is full! Cannot add file: %s\n", filename);
    }
}

// Function to perform backup of the registered files
void backup_files() {
    printf("Initiating backup...\n");
    for (int i = 0; i < file_count; i++) {
        char command[300];
        sprintf(command, "cp %s %s%s", file_list[i].name, BACKUP_DIR, file_list[i].name);
        int result = system(command);
        if (result == 0) {
            printf("File %s backed up successfully!\n", file_list[i].name);
        } else {
            printf("Failed to back up file %s.\n", file_list[i].name);
        }
    }
}

// Function to list backed-up files
void list_backed_up_files() {
    printf("Files in Backup Vault:\n");
    system("ls BackupVault/");
}

// Function to simulate the main backup operation
void apocalypse_backup_system() {
    apocalypse_wait();
    create_backup_directory();
    
    // Simulating files existing in a post-apocalyptic world
    register_file("data1.txt");
    register_file("data2.doc");
    register_file("survival_guide.pdf");
    register_file("anomaly_reports.csv");
    
    backup_files();
    list_backed_up_files();
}

int main() {
    apocalypse_backup_system();
    return 0;
}