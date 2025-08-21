//GPT-4o-mini DATASET v1.0 Category: File Synchronizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024

void happy_message() {
    printf("\n🌟 Welcome to the Happy File Synchronizer! 🌟\n");
    printf("This program will help you copy files with a smile!\n\n");
}

void copy_file(const char *src, const char *dst) {
    FILE *source_file = fopen(src, "rb");
    if (source_file == NULL) {
        perror("Oh no! Could not open the source file!");
        return;
    }

    FILE *dest_file = fopen(dst, "wb");
    if (dest_file == NULL) {
        perror("Oops! Could not create the destination file!");
        fclose(source_file);
        return;
    }

    char buffer[BUFFER_SIZE];
    size_t bytes;

    printf("✨ Starting the file copy from %s to %s...\n", src, dst);

    while ((bytes = fread(buffer, 1, BUFFER_SIZE, source_file)) > 0) {
        fwrite(buffer, 1, bytes, dest_file);
        printf("Copied %zu bytes... Keep it going! 🥳\n", bytes);
    }

    printf("🎉 File copy completed successfully! 🎉\n");

    fclose(source_file);
    fclose(dest_file);
}

void display_instructions() {
    printf("Please provide the following information:\n");
    printf("1. Source file path\n");
    printf("2. Destination file path\n\n");
}

int main() {
    happy_message();

    char src_path[100];
    char dest_path[100];

    display_instructions();

    printf("📁 Source file: ");
    scanf("%99s", src_path);
    printf("📂 Destination file: ");
    scanf("%99s", dest_path);

    copy_file(src_path, dest_path);

    printf("\n🌈 Thank you for using the Happy File Synchronizer! Have a lovely day! 🌈\n");

    return 0;
}