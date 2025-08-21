//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_FILES 10
#define MAX_NAME_LENGTH 30
#define MAX_CONTENT_LENGTH 100

typedef struct File {
    char name[MAX_NAME_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    time_t timestamp;
} File;

typedef struct Directory {
    char name[MAX_NAME_LENGTH];
    File *files[MAX_FILES];
    int file_count;
} Directory;

void create_file(Directory *dir, const char *name, const char *content) {
    if (dir->file_count >= MAX_FILES) {
        printf("Directory %s is full! The twilight of creation looms.\n", dir->name);
        return;
    }
    File *new_file = (File *)malloc(sizeof(File));
    strncpy(new_file->name, name, MAX_NAME_LENGTH);
    strncpy(new_file->content, content, MAX_CONTENT_LENGTH);
    new_file->timestamp = time(NULL);
    dir->files[dir->file_count++] = new_file;
    printf("A file named '%s' materialized in the shadowy realm of '%s'.\n", name, dir->name);
}

void list_files(Directory *dir) {
    printf("In the directory '%s', surreal tales await:\n", dir->name);
    for (int i = 0; i < dir->file_count; i++) {
        printf(" - %s (Created at: %s)", dir->files[i]->name, ctime(&(dir->files[i]->timestamp)));
    }
    if (dir->file_count == 0) {
        printf(" - No files haunt this directory's corners.\n");
    }
}

void delete_file(Directory *dir, const char *name) {
    for (int i = 0; i < dir->file_count; i++) {
        if (strcmp(dir->files[i]->name, name) == 0) {
            free(dir->files[i]);
            dir->files[i] = dir->files[dir->file_count - 1];
            dir->file_count--;
            printf("The file '%s' vanished, returning to the void.\n", name);
            return;
        }
    }
    printf("The file '%s' could not be found among the shadows.\n", name);
}

void free_directory(Directory *dir) {
    for (int i = 0; i < dir->file_count; i++) {
        free(dir->files[i]);
    }
    dir->file_count = 0;
}

int main() {
    Directory surreal_directory;
    strncpy(surreal_directory.name, "Dreamscape", MAX_NAME_LENGTH);
    surreal_directory.file_count = 0;

    create_file(&surreal_directory, "Whispers.txt", "These whispers echo in the winds of forever.");
    create_file(&surreal_directory, "DancingClouds.txt", "Clouds pirouette under the watchful eye of the moon.");
    create_file(&surreal_directory, "LostThoughts.txt", "Thoughts wander like stray cats in the alley of my mind.");

    list_files(&surreal_directory);

    delete_file(&surreal_directory, "DancingClouds.txt");
    list_files(&surreal_directory);
    
    delete_file(&surreal_directory, "Unicorns.doc"); // Testing non-existing file deletion

    create_file(&surreal_directory, "EveningRain.mp3", "Raindrops sing a lullaby to the restless night.");
    create_file(&surreal_directory, "MirroredReflections.img", "Reflections that drip with the essence of dreams.");

    list_files(&surreal_directory);
    
    free_directory(&surreal_directory);
    
    printf("As the stars fade, our directory welcomes a dreamless slumber...\n");

    return 0;
}