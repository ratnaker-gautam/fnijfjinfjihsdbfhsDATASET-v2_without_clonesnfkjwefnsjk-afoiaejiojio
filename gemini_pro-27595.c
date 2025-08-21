//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 64
#define MAX_FILES 100

typedef struct {
    char name[MAX_NAME_LEN];
    int size;
    int date;
} file_t;

typedef struct {
    char name[MAX_NAME_LEN];
    int num_files;
    file_t files[MAX_FILES];
} directory_t;

typedef struct {
    char name[MAX_NAME_LEN];
    int num_dirs;
    directory_t dirs[MAX_FILES];
} volume_t;

volume_t volume;

void init_volume(volume_t *volume) {
    strcpy(volume->name, "My Volume");
    volume->num_dirs = 0;
}

void add_directory(volume_t *volume, char *name) {
    if (volume->num_dirs >= MAX_FILES) {
        printf("Cannot add any more directories.\n");
        return;
    }

    strcpy(volume->dirs[volume->num_dirs].name, name);
    volume->dirs[volume->num_dirs].num_files = 0;
    volume->num_dirs++;
}

void add_file(directory_t *directory, char *name, int size, int date) {
    if (directory->num_files >= MAX_FILES) {
        printf("Cannot add any more files.\n");
        return;
    }

    strcpy(directory->files[directory->num_files].name, name);
    directory->files[directory->num_files].size = size;
    directory->files[directory->num_files].date = date;
    directory->num_files++;
}

void list_directory(directory_t *directory) {
    printf("Directory: %s\n", directory->name);
    for (int i = 0; i < directory->num_files; i++) {
        printf("\t%s (%d bytes, %d)\n", directory->files[i].name, directory->files[i].size, directory->files[i].date);
    }
}

void list_volume(volume_t *volume) {
    printf("Volume: %s\n", volume->name);
    for (int i = 0; i < volume->num_dirs; i++) {
        printf("\t%s\n", volume->dirs[i].name);
    }
}

int main() {
    init_volume(&volume);
    add_directory(&volume, "Documents");
    add_directory(&volume, "Pictures");
    add_directory(&volume, "Videos");

    add_file(&volume.dirs[0], "letter.txt", 1024, 1324);
    add_file(&volume.dirs[0], "report.pdf", 2048, 1325);
    add_file(&volume.dirs[0], "budget.xls", 1536, 1326);

    add_file(&volume.dirs[1], "landscape.jpg", 4096, 1327);
    add_file(&volume.dirs[1], "portrait.png", 2048, 1328);

    add_file(&volume.dirs[2], "movie.mp4", 8192, 1329);
    add_file(&volume.dirs[2], "trailer.mov", 4096, 1330);

    list_volume(&volume);
    printf("\n");
    list_directory(&volume.dirs[0]);

    return 0;
}