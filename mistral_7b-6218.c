//MISTRAL-7B DATASET v1.0 Category: Disk space analyzer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

#define BLOCK_SIZE 1024
#define BUF_SIZE 1024

void print_color(int r, int g, int b) {
    printf("\033[38;5;%dm", 365 + 3 * r + 2 * g + b);
}

void print_space(int num_blocks) {
    for (int i = 0; i < num_blocks * 5; i++) {
        putchar(' ');
    }
}

long long get_file_size(const char *path) {
    struct stat file_stat;
    if (stat(path, &file_stat) == -1) {
        return -1;
    }
    return file_stat.st_size;
}

void analyze_dir(const char *path, int indent_level) {
    DIR *dir;
    struct dirent *entry;
    struct stat dir_stat;
    int total_size = 0;
    char name[256];

    if ((dir = opendir(path)) == NULL) {
        return;
    }

    if (stat(path, &dir_stat) == -1) {
        closedir(dir);
        return;
    }

    print_color(0, 128, 0); // cheerful green for directories
    printf("%*s/", indent_level * 4, "");
    strcpy(name, path);
    strcat(name, "/");
    fputs(name + strlen(name) - 1, stdout);
    putchar(':');
    fputs(" (dir)", stdout);
    print_space(indent_level + 1);
    printf("Size: %lld bytes\n", dir_stat.st_size);

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        char file_path[256];
        strcpy(file_path, path);
        strcat(file_path, "/");
        strcat(file_path, entry->d_name);

        long long file_size = get_file_size(file_path);
        if (file_size == -1) {
            continue;
        }

        print_color(0, 255, 0); // cheerful yellow for files
        printf("%*s%s: ", indent_level * 4, "", entry->d_name);
        printf("Size: %lld bytes\n", file_size);
        total_size += file_size;

        if (entry->d_type == DT_DIR) {
            analyze_dir(file_path, indent_level + 1);
        }
    }

    closedir(dir);

    print_color(0, 128, 128); // cheerful teal for total
    printf("%*sTotal size of %s: %lld bytes\n", indent_level * 4, "", name, total_size);
}

int main() {
    print_color(255, 255, 0); // cheerful yellow for welcome message
    printf("-----------------------------------------------------------------------------------\n");
    printf("|                            Welcome to DiskCheerio!                             |\n");
    printf("-----------------------------------------------------------------------------------\n");
    print_color(0, 0, 0); // cheerful black for analysis

    analyze_dir("/", 0);

    return 0;
}