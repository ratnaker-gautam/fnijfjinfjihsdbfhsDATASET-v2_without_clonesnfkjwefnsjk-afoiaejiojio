//GPT-4o-mini DATASET v1.0 Category: File Synchronizer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>

#define BUFFER_SIZE 1024

void romantic_print(const char *message) {
    for (int i = 0; message[i] != '\0'; i++) {
        printf("%c", message[i]);
        fflush(stdout);
        usleep(50000); // Pause for 0.05 seconds to create a romantic feel
    }
    printf("\n");
}

void sync_files(const char *source, const char *destination) {
    FILE *src, *dest;
    char buffer[BUFFER_SIZE];
    size_t bytes;

    romantic_print("Ah, my dear files, let us intertwine our fates...");

    src = fopen(source, "rb");
    if (!src) {
        romantic_print("Alas, I cannot find your source to embrace...");
        return;
    }

    dest = fopen(destination, "wb");
    if (!dest) {
        romantic_print("Oh, sweet destination! Why must you elude me?");
        fclose(src);
        return;
    }

    while ((bytes = fread(buffer, 1, BUFFER_SIZE, src)) > 0) {
        fwrite(buffer, 1, bytes, dest);
        romantic_print("Transferring memories...");
    }

    romantic_print("Our connection is now complete. Forever entwined!");
    
    fclose(src);
    fclose(dest);
}

void romantic_synchronize(const char *source_folder, const char *dest_folder) {
    DIR *dir;
    struct dirent *entry;
    char source_path[512];
    char dest_path[512];

    romantic_print("As the stars align, let us venture forth...");

    dir = opendir(source_folder);
    if (!dir) {
        romantic_print("Ah, the source directory is but a dream...");
        return;
    }

    while ((entry = readdir(dir))) {
        if (entry->d_type == DT_REG) { // Only regular files
            snprintf(source_path, sizeof(source_path), "%s/%s", source_folder, entry->d_name);
            snprintf(dest_path, sizeof(dest_path), "%s/%s", dest_folder, entry->d_name);

            romantic_print("I see a lovely file named...");
            romantic_print(entry->d_name);

            sync_files(source_path, dest_path);
        }
    }

    romantic_print("Our journey through the files has come to an end.");
    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        romantic_print("Oh, dear heart! Please provide me with a source and a destination folder...");
        printf("Usage: %s <source_folder> <destination_folder>\n", argv[0]);
        return 1;
    }

    romantic_print("With love and code, I shall sync our dear folders...");
    romantic_synchronize(argv[1], argv[2]);

    romantic_print("Until we meet again, brilliant minds!");
    return 0;
}