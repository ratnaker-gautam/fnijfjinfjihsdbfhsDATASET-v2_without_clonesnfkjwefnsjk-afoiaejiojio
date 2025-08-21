//MISTRAL-7B DATASET v1.0 Category: System administration ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define RANDOM_DIR_NAME_LENGTH 10
#define RANDOM_FILE_NAME_LENGTH 8

void generate_random_string(char *str, int length) {
    int i;
    for (i = 0; i < length; i++) {
        str[i] = (rand() % 26) + 'a';
    }
    str[length] = '\0';
}

int main() {
    char random_dir_name[RANDOM_DIR_NAME_LENGTH + 1];
    char random_file_name[RANDOM_FILE_NAME_LENGTH + 1];

    srand(time(NULL));

    generate_random_string(random_dir_name, RANDOM_DIR_NAME_LENGTH);
    generate_random_string(random_file_name, RANDOM_FILE_NAME_LENGTH);

    printf("Creating hidden directory: %s\n", random_dir_name);
    mkdir(random_dir_name, 0700 | S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH);

    chdir(random_dir_name);

    printf("Creating hidden file: %s\n", random_file_name);
    int fd = open(random_file_name, O_CREAT | O_TRUNC | O_RDWR, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    close(fd);

    chown(random_dir_name, 0, 0);
    chown(random_file_name, 0, 0);

    printf("Setting ownership to root:root for directory %s and file %s\n", random_dir_name, random_file_name);

    chmod(random_dir_name, 0700);
    chmod(random_file_name, 0600);

    printf("Setting permissions to rwxrwx--- for directory %s and file %s\n", random_dir_name, random_file_name);

    chdir("..");
    rmdir(random_dir_name);
    unlink(random_file_name);

    printf("Deleted hidden directory: %s and file: %s\n", random_dir_name, random_file_name);

    return 0;
}