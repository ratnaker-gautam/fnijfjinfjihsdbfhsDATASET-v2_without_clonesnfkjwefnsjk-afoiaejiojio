//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

void printFileInfo(const char *filename) {
    struct stat fileStat;

    // Fetch file stats
    if (stat(filename, &fileStat) < 0) {
        perror("Could not retrieve file info");
        return;
    }

    // Magic! Let's dance with numbers to get file details
    printf("\n📄 File Metadata for: %s 🕵️‍♂️\n", filename);
    printf("----------------------------------\n");

    // File type determination
    if (S_ISREG(fileStat.st_mode))
        printf("🔹 File Type: Regular File\n");
    else if (S_ISDIR(fileStat.st_mode))
        printf("🔹 File Type: Directory\n");
    else if (S_ISLNK(fileStat.st_mode))
        printf("🔹 File Type: Symbolic Link\n");
    else
        printf("🔹 File Type: Other\n");    

    // File size in bytes
    printf("🔹 File Size: %lld bytes\n", (long long) fileStat.st_size);

    // Last time modified
    char timeBuffer[26];
    struct tm* tm_info;

    tm_info = localtime(&fileStat.st_mtime);
    strftime(timeBuffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
    printf("🔹 Last Modified: %s\n", timeBuffer);

    // Last time accessed
    tm_info = localtime(&fileStat.st_atime);
    strftime(timeBuffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
    printf("🔹 Last Accessed: %s\n", timeBuffer);

    // Last time changed (inode data)
    tm_info = localtime(&fileStat.st_ctime);
    strftime(timeBuffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
    printf("🔹 Last Status Change: %s\n", timeBuffer);

    printf("----------------------------------\n");
}

int main(int argc, char *argv[]) {
    // Let’s set the stage for our adventure
    printf("🌟 Welcome to the Magical Metadata Extractor! 🌟\n");

    // Check if files have been provided to analyze
    if (argc < 2) {
        printf("❌ Oops! You forgot to provide some file names!\n");
        printf("Usage: %s [file1 file2 ...]\n", argv[0]);
        return 1;
    }

    // Let's explore each file passed in
    for (int i = 1; i < argc; i++) {
        printf("\n🔍 Analyzing: %s ...\n", argv[i]);
        printFileInfo(argv[i]);
    }

    // The big finish!
    printf("🎉 That’s all folks! Happy exploring! 🎉\n");
    return 0;
}