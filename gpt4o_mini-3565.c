//GPT-4o-mini DATASET v1.0 Category: Antivirus scanner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

// Define a structure for the Guardian to hold its attributes
typedef struct Guardian {
    char name[50];
    char *malicious_signatures[5];
    int sig_count;
    int found_count;
} Guardian;

// Function to initialize the Guardian
void initialize_guardian(Guardian *g, const char *name) {
    strcpy(g->name, name);
    g->malicious_signatures[0] = "malware";
    g->malicious_signatures[1] = "trojan";
    g->malicious_signatures[2] = "virus";
    g->malicious_signatures[3] = "ransomware";
    g->malicious_signatures[4] = "spyware";
    g->sig_count = 5;
    g->found_count = 0;
}

// Function to scan a file for malicious signatures
void scan_file(Guardian *g, const char *file_path) {
    FILE *file = fopen(file_path, "r");
    if (!file) {
        perror("Failed to open file");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        for (int i = 0; i < g->sig_count; i++) {
            if (strstr(line, g->malicious_signatures[i]) != NULL) {
                printf("%s found in %s\n", g->malicious_signatures[i], file_path);
                g->found_count++;
            }
        }
    }
    fclose(file);
}

// Function to scan a directory recursively
void scan_directory(Guardian *g, const char *dir_path) {
    struct dirent *entry;
    DIR *dp = opendir(dir_path);

    if (dp == NULL) {
        perror("Couldn't open directory");
        return;
    }

    while ((entry = readdir(dp))) {
        if (strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0) {
            char path[1024];
            snprintf(path, sizeof(path), "%s/%s", dir_path, entry->d_name);
            struct stat statbuf;

            if (stat(path, &statbuf) == -1) {
                perror("stat error");
                continue;
            }

            if (S_ISDIR(statbuf.st_mode)) {
                printf("%s delves deeper into %s...\n", g->name, path);
                scan_directory(g, path); // Recursively scan subdirectory
            } else if (S_ISREG(statbuf.st_mode)) {
                printf("%s inspects %s...\n", g->name, path);
                scan_file(g, path); // Scan the file
            }
        }
    }

    closedir(dp);
}

// Function to report findings
void report_findings(Guardian *g) {
    if (g->found_count == 0) {
        printf("%s reports: No malicious entities found.\n", g->name);
    } else {
        printf("%s reports: %d malicious entities detected!\n", g->name, g->found_count);
    }
}

int main() {
    Guardian ancient_guardian;
    initialize_guardian(&ancient_guardian, "Ancient Guardian");

    const char *directory_to_scan = "."; // Current directory
    printf("%s awakens to scan the realm...\n", ancient_guardian.name);
    
    scan_directory(&ancient_guardian, directory_to_scan);
    report_findings(&ancient_guardian);

    return 0;
}