//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

int main() {
    // Simulate a file system with three directories and five files
    struct stat rootStat;
    struct stat dir1Stat;
    struct stat dir2Stat;
    struct stat dir3Stat;
    struct stat file1Stat;
    struct stat file2Stat;
    struct stat file3Stat;
    struct stat file4Stat;
    struct stat file5Stat;

    // Initialize all stat structures with default values
    memset(&rootStat, 0, sizeof(rootStat));
    memset(&dir1Stat, 0, sizeof(dir1Stat));
    memset(&dir2Stat, 0, sizeof(dir2Stat));
    memset(&dir3Stat, 0, sizeof(dir3Stat));
    memset(&file1Stat, 0, sizeof(file1Stat));
    memset(&file2Stat, 0, sizeof(file2Stat));
    memset(&file3Stat, 0, sizeof(file3Stat));
    memset(&file4Stat, 0, sizeof(file4Stat));
    memset(&file5Stat, 0, sizeof(file5Stat));

    // Define the file system structure
    struct directory {
        char* name;
        struct directory* next;
    } dir1, dir2, dir3;
    struct file {
        char* name;
        struct file* next;
    } file1, file2, file3, file4, file5;

    // Create root directory
    dir1.name = "root";
    dir2.name = "dir1";
    dir3.name = "dir2";
    dir1.next = &dir2;
    dir2.next = &dir3;

    // Create files in directories
    file1.name = "file1.txt";
    file2.name = "file2.txt";
    file3.name = "file3.txt";
    file4.name = "file4.txt";
    file5.name = "file5.txt";
    file1.next = &file2;
    file2.next = &file3;
    file3.next = &file4;
    file4.next = &file5;

    // Print the file system structure
    printf("File System Structure:\n");
    printf("- root\n");
    printf("  - dir1\n");
    printf("    - file1.txt\n");
    printf("    - file2.txt\n");
    printf("  - dir2\n");
    printf("    - file3.txt\n");
    printf("    - file4.txt\n");
    printf("    - file5.txt\n");

    // Clean up and exit
    return 0;
}