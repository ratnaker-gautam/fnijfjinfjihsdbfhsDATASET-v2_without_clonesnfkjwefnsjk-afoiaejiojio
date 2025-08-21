//GPT-4o-mini DATASET v1.0 Category: Disk space analyzer ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/statvfs.h>

#define MAX_PATH_LENGTH 1024
#define MAX_DRIVES 26

// Function Prototypes
void analyze_storage();
void display_storage_info(const char *drive, struct statvfs *stats);
void convert_bytes_to_human_readable(unsigned long long bytes, char *output, size_t size);

// Main function
int main() {
    printf("=== Galactic Disk Space Analyzer v2.0 ===\n");
    printf("Welcome to the future of file management!\n");
    analyze_storage();

    return 0;
}

// Function to analyze storage for available drives
void analyze_storage() {
    for (char drive = 'A'; drive <= 'Z'; drive++) {
        char drive_path[MAX_PATH_LENGTH];
        snprintf(drive_path, sizeof(drive_path), "/mnt/%c", drive);
        
        struct statvfs stats;
        if (statvfs(drive_path, &stats) == 0) {
            display_storage_info(drive_path, &stats);
        } else {
            printf("Drive %c: Not accessible.\n", drive);
        }
    }
}

// Function to display storage information
void display_storage_info(const char *drive, struct statvfs *stats) {
    unsigned long long total = stats->f_blocks * stats->f_frsize;
    unsigned long long free = stats->f_bfree * stats->f_frsize;
    unsigned long long used = total - free;

    char total_human[20], free_human[20], used_human[20];
    convert_bytes_to_human_readable(total, total_human, sizeof(total_human));
    convert_bytes_to_human_readable(free, free_human, sizeof(free_human));
    convert_bytes_to_human_readable(used, used_human, sizeof(used_human));

    printf("Drive: %s\n", drive);
    printf("Total Space: %s\n", total_human);
    printf("Used Space: %s\n", used_human);
    printf("Free Space: %s\n", free_human);
    printf("-----------------------------------------\n");
}

// Function to convert bytes to a human-readable format
void convert_bytes_to_human_readable(unsigned long long bytes, char *output, size_t size) {
    const char *units[] = {"B", "KB", "MB", "GB", "TB"};
    int index = 0;
    double count = (double)bytes;

    while (count >= 1024 && index < 4) {
        count /= 1024;
        index++;
    }

    snprintf(output, size, "%.2f %s", count, units[index]);
}