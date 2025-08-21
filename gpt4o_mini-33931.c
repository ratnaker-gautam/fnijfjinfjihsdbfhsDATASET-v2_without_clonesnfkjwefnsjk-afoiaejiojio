//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_FILES 10
#define MAX_LENGTH 50

typedef struct File {
    char name[MAX_LENGTH];
    char content[MAX_LENGTH * 2];
} File;

typedef struct Directory {
    char name[MAX_LENGTH];
    File files[MAX_FILES];
    int file_count;
} Directory;

void create_file(Directory *dir, const char *name, const char *content) {
    if (dir->file_count >= MAX_FILES) {
        printf("Alas, the directory is full! No more files can be forged!\n");
        return;
    }
    
    File *new_file = &dir->files[dir->file_count];
    strcpy(new_file->name, name);
    strcpy(new_file->content, content);
    dir->file_count++;
    printf("A new scroll titled '%s' hath been inscribed within the directory of '%s'.\n", name, dir->name);
}

void read_file(Directory *dir, const char *name) {
    for (int i = 0; i < dir->file_count; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            printf("The contents of the scroll '%s': %s\n", name, dir->files[i].content);
            return;
        }
    }
    printf("The scroll titled '%s' could not be found in the directory of '%s'.\n", name, dir->name);
}

void delete_file(Directory *dir, const char *name) {
    for (int i = 0; i < dir->file_count; i++) {
        if (strcmp(dir->files[i].name, name) == 0) {
            for (int j = i; j < dir->file_count - 1; j++) {
                dir->files[j] = dir->files[j + 1];
            }
            dir->file_count--;
            printf("The scroll '%s' hath been removed from the realm of '%s'.\n", name, dir->name);
            return;
        }
    }
    printf("The scroll '%s' could not be found, thus it remains in the mortal realm.\n", name);
}

void list_files(Directory *dir) {
    if (dir->file_count == 0) {
        printf("The directory of '%s' is empty, devoid of any scrolls.\n", dir->name);
        return;
    }
    printf("In the directory of '%s':\n", dir->name);
    for (int i = 0; i < dir->file_count; i++) {
        printf("- %s\n", dir->files[i].name);
    }
}

int main() {
    Directory my_directory;
    strcpy(my_directory.name, "Temple Library");
    my_directory.file_count = 0;

    printf("Welcome, noble user, to the ancient\n");
    printf("***** %s *****\n", my_directory.name);

    create_file(&my_directory, "Grail Manuscript", "The secrets of the Holy Grail lies within...");
    create_file(&my_directory, "Knight's Code", "Honor, Valor, and Loyalty are the virtues we uphold.");
    create_file(&my_directory, "Dragon Lore", "Tales of those fire-breathing beasts from the Eastern lands.");

    list_files(&my_directory);

    read_file(&my_directory, "Grail Manuscript");
    read_file(&my_directory, "Non-Existent Scroll");

    delete_file(&my_directory, "Knight's Code");
    list_files(&my_directory);

    delete_file(&my_directory, "Knight's Code");

    return 0;
}