//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define CONFIG_FILE "backup_config.txt"
#define MAX_PATH 256
#define MAX_FILES 100

typedef struct {
    char source[MAX_PATH];
    char destination[MAX_PATH];
} BackupConfig;

void load_config(BackupConfig *config) {
    FILE *file = fopen(CONFIG_FILE, "r");
    if (!file) {
        perror("Could not open config file");
        exit(EXIT_FAILURE);
    }
    fscanf(file, "%s %s", config->source, config->destination);
    fclose(file);
}

void log_activity(const char *message) {
    FILE *log_file = fopen("backup_log.txt", "a");
    if (log_file) {
        fprintf(log_file, "%s\n", message);
        fclose(log_file);
    }
}

int copy_file(const char *source_file, const char *dest_file) {
    FILE *src = fopen(source_file, "rb");
    if (!src) {
        perror("Source file open failed");
        return -1;
    }
    FILE *dest = fopen(dest_file, "wb");
    if (!dest) {
        fclose(src);
        perror("Destination file open failed");
        return -1;
    }
    
    char buffer[1024];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        fwrite(buffer, 1, bytes, dest);
    }

    fclose(src);
    fclose(dest);
    return 0;
}

void backup_files(const BackupConfig *config) {
    DIR *dir = opendir(config->source);
    if (!dir) {
        perror("Source directory open failed");
        log_activity("Failed to open source directory");
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type == DT_REG) { // Only regular files
            char source_file[MAX_PATH];
            char dest_file[MAX_PATH];
            snprintf(source_file, sizeof(source_file), "%s/%s", config->source, entry->d_name);
            snprintf(dest_file, sizeof(dest_file), "%s/%s", config->destination, entry->d_name);

            if (copy_file(source_file, dest_file) == 0) {
                char log_message[MAX_PATH + 50];
                snprintf(log_message, sizeof(log_message), "Copied %s to %s", source_file, dest_file);
                log_activity(log_message);
            }
        }
    }
    closedir(dir);
    log_activity("Backup completed successfully.");
}

void print_help() {
    printf("Usage: backup [--config <config file>]\n");
    printf("Default config file is %s\n", CONFIG_FILE);
}

int main(int argc, char *argv[]) {
    BackupConfig config;
    strcpy(config.source, ".");
    strcpy(config.destination, "./backup");
    
    if (argc > 1 && strcmp(argv[1], "--config") == 0) {
        if (argc > 2) {
            snprintf(CONFIG_FILE, sizeof(CONFIG_FILE), "%s", argv[2]);
        } else {
            print_help();
            return EXIT_FAILURE;
        }
    }

    load_config(&config);
    
    struct stat st = {0};
    if (stat(config.destination, &st) == -1) {
        mkdir(config.destination, 0700);
    }

    backup_files(&config);
    
    return EXIT_SUCCESS;
}