//LLAMA2-13B DATASET v1.0 Category: File system simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_FILES 100

typedef struct {
    char name[MAX_NAME_LEN];
    char contents[100];
} file_t;

typedef struct {
    file_t files[MAX_FILES];
    int curr_file;
} file_system_t;

void init_file_system(file_system_t *fs) {
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        fs->files[i].name[0] = '\0';
        fs->files[i].contents[0] = '\0';
    }
    fs->curr_file = 0;
}

void add_file(file_system_t *fs, char *name, char *contents) {
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(fs->files[i].name, name) != 0) {
            break;
        }
    }
    if (i == MAX_FILES) {
        printf("Error: too many files\n");
        return;
    }
    strcpy(fs->files[i].name, name);
    strcpy(fs->files[i].contents, contents);
}

void list_files(file_system_t *fs) {
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        printf("%d: %s\n", i, fs->files[i].name);
    }
}

void delete_file(file_system_t *fs, char *name) {
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            break;
        }
    }
    if (i == MAX_FILES) {
        printf("Error: file not found\n");
        return;
    }
    memset(fs->files[i].name, 0, sizeof(fs->files[i].name));
    memset(fs->files[i].contents, 0, sizeof(fs->files[i].contents));
}

void modify_file(file_system_t *fs, char *name, char *contents) {
    int i;
    for (i = 0; i < MAX_FILES; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            break;
        }
    }
    if (i == MAX_FILES) {
        printf("Error: file not found\n");
        return;
    }
    strcpy(fs->files[i].contents, contents);
}

int main() {
    srand(time(NULL));
    file_system_t fs;
    init_file_system(&fs);

    char name[] = "example.txt";
    char contents[] = "This is a random file contents";
    add_file(&fs, name, contents);

    name[0] = 'd';
    name[1] = 'e';
    name[2] = 'l';
    name[3] = 'e';
    name[4] = 't';
    name[5] = 'e';
    name[6] = 'x';
    name[7] = 'a';
    name[8] = 'm';
    name[9] = 'p';
    name[10] = '\0';
    char del_name[] = "del.txt";
    delete_file(&fs, del_name);

    name[0] = 'm';
    name[1] = 'o';
    name[2] = 'd';
    name[3] = 'i';
    name[4] = 'f';
    name[5] = 'i';
    name[6] = 'e';
    name[7] = 'x';
    name[8] = 't';
    name[9] = 'e';
    name[10] = 'x';
    name[11] = '\0';
    char mod_name[] = "modify.txt";
    modify_file(&fs, mod_name, "This is a modified file contents");

    list_files(&fs);

    return 0;
}