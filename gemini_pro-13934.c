//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>

// Hey there, my curious friend! Ready to peek into a wondrous C File System simulation?
// Let's get you a bird's-eye view!

// Our very own virtual disk with a humble 1MB storage capacity, just like an old-school floppy!
#define DISK_SIZE 1024 * 1024

// An array of sectors, each holding 512 bytes, a chunk of our virtual disk.
unsigned char disk[DISK_SIZE];

typedef struct {
    char name[32];         // File name (max 31 characters)
    unsigned int size;      // File size in bytes
    unsigned int start;     // Starting sector on the disk
} DirectoryEntry;

// Our directory, holding up to 10 file entries, like a tiny yet mighty gatekeeper!
DirectoryEntry directory[10];

// A pointer to our current working directory within the directory array.
int current_dir = 0;

// Function to write a file to our virtual disk. Ready? Here we go!
void write_file(char *filename, unsigned char *data, unsigned int size) {
    // First, let's find a free spot on our virtual disk.
    unsigned int start = 0;
    while (start < DISK_SIZE && disk[start] != 0) {
        start += 512;
    }

    // Uh-oh, our disk is full! Time to outcry an error!
    if (start == DISK_SIZE) {
        printf("Error: Disk full!\n");
        return;
    }

    // Perfect! We've got some space. Let's copy the file data into our disk.
    memcpy(&disk[start], data, size);

    // Now, let's update our directory with the new file's details.
    strcpy(directory[current_dir].name, filename);
    directory[current_dir].size = size;
    directory[current_dir].start = start;

    // Hooray! One more file added to our virtual kingdom.
    current_dir++;
}

// Reading a file? Piece of cake! Let's dive in.
void read_file(char *filename) {
    // First, let's find the file in our directory.
    int i;
    for (i = 0; i < current_dir; i++) {
        if (strcmp(directory[i].name, filename) == 0) {
            break;
        }
    }

    // Oops, file not found! Time to pout.
    if (i == current_dir) {
        printf("Error: File not found!\n");
        return;
    }

    // Aha! We've got it. Let's read the file's data.
    unsigned char data[directory[i].size];
    memcpy(data, &disk[directory[i].start], directory[i].size);

    // Ready for the grand reveal!
    printf("File contents:\n%s\n", data);
}

// Deleting a file? No problem! Let's make some room.
void delete_file(char *filename) {
    // First, let's find the file in our directory.
    int i;
    for (i = 0; i < current_dir; i++) {
        if (strcmp(directory[i].name, filename) == 0) {
            break;
        }
    }

    // Oops, file not found! Time to pout again.
    if (i == current_dir) {
        printf("Error: File not found!\n");
        return;
    }

    // Gotcha! Let's free up the disk space and erase it from the directory.
    memset(&disk[directory[i].start], 0, directory[i].size);
    directory[i] = directory[current_dir - 1];
    current_dir--;

    // And just like that, it's gone!
    printf("File deleted successfully.\n");
}

// Feeling adventurous? Let's explore our virtual directory.
void list_files() {
    // Let's loop through our directory and show off what we've got!
    for (int i = 0; i < current_dir; i++) {
        printf("%s (%u bytes)\n", directory[i].name, directory[i].size);
    }
}

// Surprise! Bonus round! Let's create a directory.
void create_directory(char *dirname) {
    // Hmm, let's check if we can create a new directory first.
    if (current_dir == 10) {
        printf("Error: Max number of directories reached!\n");
        return;
    }

    // Sounds good! Let's add the directory to our directory.
    strcpy(directory[current_dir].name, dirname);
    directory[current_dir].size = 0;
    directory[current_dir].start = 0;
    current_dir++;

    // And voila! A new directory is born.
    printf("Directory created successfully.\n");
}

// Main function! The grand entrance!
int main() {
    // Welcome to our little file system simulation!
    printf("Welcome to the incredible C File System Simulation!\n");

    // Initializing our virtual disk with zeros, just to be tidy.
    memset(disk, 0, DISK_SIZE);

    // Creating our root directory.
    strcpy(directory[0].name, "/");
    directory[0].size = 0;
    directory[0].start = 0;
    current_dir = 1;

    // Let's play around with some commands!
    char command[100];
    while (1) {
        printf("> ");
        scanf("%s", command);

        if (strcmp(command, "write") == 0) {
            char filename[32];
            unsigned int size;
            unsigned char data[1024];

            printf("Enter filename: ");
            scanf("%s", filename);
            printf("Enter file size: ");
            scanf("%u", &size);
            printf("Enter file data: ");
            scanf("%s", data);

            write_file(filename, data, size);
        } else if (strcmp(command, "read") == 0) {
            char filename[32];

            printf("Enter filename: ");
            scanf("%s", filename);

            read_file(filename);
        } else if (strcmp(command, "delete") == 0) {
            char filename[32];

            printf("Enter filename: ");
            scanf("%s", filename);

            delete_file(filename);
        } else if (strcmp(command, "list") == 0) {
            list_files();
        } else if (strcmp(command, "create_dir") == 0) {
            char dirname[32];

            printf("Enter directory name: ");
            scanf("%s", dirname);

            create_directory(dirname);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command!\n");
        }
    }

    // Time to wrap up our file system simulation!
    printf("Thank you for playing! Remember, it's just a simulation!\n");
    return 0;
}