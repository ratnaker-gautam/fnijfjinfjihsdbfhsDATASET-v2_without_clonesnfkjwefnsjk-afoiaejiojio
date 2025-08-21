//Falcon2-11B DATASET v1.0 Category: File handling ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>

int create_directory(const char *name) {
    struct dirent *dent;
    DIR *dir;

    if ((dir = opendir(".")) == NULL) {
        printf("Could not open directory '.'\n");
        return 1;
    }

    while ((dent = readdir(dir))!= NULL) {
        if (strcmp(dent->d_name, name) == 0) {
            closedir(dir);
            printf("Directory '%s' already exists\n", name);
            return 1;
        }
    }

    if ((mkdir(name)) == -1) {
        closedir(dir);
        printf("Could not create directory '%s'\n", name);
        return 1;
    }

    closedir(dir);
    printf("Directory '%s' created\n", name);
    return 0;
}

void list_files(const char *path) {
    struct dirent *dent;
    DIR *dir;

    if ((dir = opendir(path)) == NULL) {
        printf("Could not open directory '%s'\n", path);
        return;
    }

    while ((dent = readdir(dir))!= NULL) {
        printf("%s\n", dent->d_name);
    }

    closedir(dir);
}

int delete_file(const char *name) {
    struct dirent *dent;
    DIR *dir;

    if ((dir = opendir(".")) == NULL) {
        printf("Could not open directory '.'\n");
        return 1;
    }

    while ((dent = readdir(dir))!= NULL) {
        if (strcmp(dent->d_name, name) == 0) {
            closedir(dir);
            remove(name);
            printf("File '%s' deleted\n", name);
            return 0;
        }
    }

    closedir(dir);
    printf("File '%s' not found\n", name);
    return 1;
}

int main() {
    char command[100];

    while (1) {
        printf("File Manager Program\n");
        printf("Enter command ('create', 'delete', or 'list'): ");
        fgets(command, sizeof(command), stdin);

        if (strncmp(command, "create", 6) == 0) {
            char name[100];
            printf("Enter name of directory to create: ");
            fgets(name, sizeof(name), stdin);

            if (create_directory(name) == 0) {
                printf("Directory created successfully\n");
            }
        } else if (strncmp(command, "delete", 6) == 0) {
            char name[100];
            printf("Enter name of file to delete: ");
            fgets(name, sizeof(name), stdin);

            if (delete_file(name) == 0) {
                printf("File deleted successfully\n");
            }
        } else if (strncmp(command, "list", 4) == 0) {
            char path[100];
            printf("Enter path of directory to list files in: ");
            fgets(path, sizeof(path), stdin);

            list_files(path);
        } else {
            printf("Unknown command\n");
        }
    }
}