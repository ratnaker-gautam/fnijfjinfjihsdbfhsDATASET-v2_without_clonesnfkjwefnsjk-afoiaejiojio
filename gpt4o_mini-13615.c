//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

void create_backup(const char* original_file) {
    char backup_filename[256];
    time_t now;
    struct tm *tm_info;

    time(&now);
    tm_info = localtime(&now);
    strftime(backup_filename, sizeof(backup_filename), "%Y%m%d_%H%M%S", tm_info);
    char full_backup_name[300];
    
    sprintf(full_backup_name, "%s_backup_%s.txt", original_file, backup_filename);

    FILE *source_file = fopen(original_file, "r");
    if (source_file == NULL) {
        fprintf(stderr, "The original is a phantom, can't grasp its essence: %s\n", original_file);
        exit(EXIT_FAILURE);
    }

    FILE *dest_file = fopen(full_backup_name, "w");
    if (dest_file == NULL) {
        fprintf(stderr, "In an alternate reality, we cannot create backups: %s\n", full_backup_name);
        fclose(source_file);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, BUFFER_SIZE, source_file) != NULL) {
        // If the line contains "dream", replace it with "reality"
        char *dream_pos = strstr(buffer, "dream");
        if (dream_pos != NULL) {
            strncpy(buffer + (dream_pos - buffer), "reality", strlen("reality"));
            buffer[(dream_pos - buffer) + strlen("reality")] = '\0'; // close the string
        }
        fprintf(dest_file, "%s", buffer);
    }

    printf("A backup of the original was created in the spiraling void: %s\n", full_backup_name);

    fclose(source_file);
    fclose(dest_file);
}

void list_backups(const char* base_name) {
    char command[256];
    sprintf(command, "ls | grep %s_backup", base_name);
    printf("In the labyrinth of existence, the backups are:\n");
    system(command);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "The cosmic jesters demand an original file name: \n");
        fprintf(stderr, "Usage: %s <original_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *original_file = argv[1];
    
    create_backup(original_file);
    list_backups(original_file);

    // The unpredictable dance of life demands more frequent backups.
    while(1) {
        printf("In an attempt to capture the ephemeral, another backup will be created in 10 seconds... \n");
        sleep(10);
        create_backup(original_file);
    }

    return EXIT_SUCCESS;
}