//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void sweet_nightingale(const char *source, const char *destination) {
    FILE *src, *dest;
    char buffer[1024];
    size_t bytesRead;

    // Open the source file
    src = fopen(source, "rb");
    if (src == NULL) {
        perror("Oh, how my heart aches! Unable to open the source file");
        return;
    }

    // Creating a unique destination filename
    time_t t;
    struct tm *tm_info;
    char timeBuffer[30];

    time(&t);
    tm_info = localtime(&t);
    strftime(timeBuffer, sizeof(timeBuffer), "%Y%m%d_%H%M%S", tm_info);

    // Construct the destination path
    char destPath[256];
    snprintf(destPath, sizeof(destPath), "%s_backup_%s.bak", destination, timeBuffer);

    // Open the destination file
    dest = fopen(destPath, "wb");
    if (dest == NULL) {
        perror("Alas! The stars have not aligned. Unable to create the backup file");
        fclose(src);
        return;
    }

    // Copying content from source to destination
    while ((bytesRead = fread(buffer, sizeof(char), sizeof(buffer), src)) > 0) {
        fwrite(buffer, sizeof(char), bytesRead, dest);
    }

    printf("Oh beloved, your file has been safely backed up as: %s\n", destPath);

    // Closing the files
    fclose(src);
    fclose(dest);
}

int main() {
    char sourceFile[256];
    char destinationFolder[256];

    printf("Dearest, please whisper the path of the file you wish to backup: ");
    fgets(sourceFile, sizeof(sourceFile), stdin);
    sourceFile[strcspn(sourceFile, "\n")] = '\0';  // Remove trailing newline

    printf("And to which enchanting place shall I carry this file? (Destination folder): ");
    fgets(destinationFolder, sizeof(destinationFolder), stdin);
    destinationFolder[strcspn(destinationFolder, "\n")] = '\0';  // Remove trailing newline

    // A beautiful invocation of the backup function
    sweet_nightingale(sourceFile, destinationFolder);
    
    // A parting message
    printf("With every byte saved, know that your heart's data is safe with me. Until next time!\n");
    
    return 0;
}