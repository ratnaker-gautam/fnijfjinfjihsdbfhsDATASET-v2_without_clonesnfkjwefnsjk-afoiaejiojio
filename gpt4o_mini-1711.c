//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void display_welcome_message() {
    printf("=====================================\n");
    printf("🎉 Welcome to the Happy File Backup 🎉\n");
    printf("=====================================\n");
    printf("Let's make sure your files are safe and sound! 😊\n");
}

void display_goodbye_message() {
    printf("=====================================\n");
    printf("🎉 Thank you for using the Happy File Backup! 🎉\n");
    printf("=====================================\n");
    printf("Keep your files backed up and happy! ✨\n");
}

int backup_file(const char *source_path, const char *backup_path) {
    FILE *source_file = fopen(source_path, "rb");
    if (source_file == NULL) {
        printf("😢 Oops! Unable to open the source file: %s\n", source_path);
        return -1;
    }

    FILE *backup_file = fopen(backup_path, "wb");
    if (backup_file == NULL) {
        printf("😢 Oops! Unable to open the backup file: %s\n", backup_path);
        fclose(source_file);
        return -1;
    }

    char buffer[1024];
    size_t bytes;

    printf("🌟 Starting the backup process... 🌟\n");
    while ((bytes = fread(buffer, sizeof(char), sizeof(buffer), source_file)) > 0) {
        fwrite(buffer, sizeof(char), bytes, backup_file);
    }

    printf("✅ Backup completed successfully! Your file is safe! 🎉\n");

    fclose(source_file);
    fclose(backup_file);
    return 0;
}

int main() {
    display_welcome_message();

    char source[256];
    char backup[256];

    printf("🔍 Please enter the path to the file you want to back up: ");
    fgets(source, sizeof(source), stdin);
    source[strcspn(source, "\n")] = 0; // Remove newline character

    printf("🏠 Enter the path where you want to save the backup: ");
    fgets(backup, sizeof(backup), stdin);
    backup[strcspn(backup, "\n")] = 0; // Remove newline character

    if (backup_file(source, backup) == 0) {
        printf("🎈 Your backup is ready at: %s\n", backup);
    } else {
        printf("🚫 Backup failed. Please check the paths and try again.\n");
    }

    display_goodbye_message();
    return 0;
}