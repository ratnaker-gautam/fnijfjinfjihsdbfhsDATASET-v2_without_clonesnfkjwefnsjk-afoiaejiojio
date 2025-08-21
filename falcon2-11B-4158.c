//Falcon2-11B DATASET v1.0 Category: Disk space analyzer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/types.h>
#include <dirent.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <limits.h>
#include <stdint.h>

void my_handler(int sig) {
    printf("Caught signal %d\n", sig);
    exit(EXIT_SUCCESS);
}

void print_usage() {
    printf("Usage:./disk_space_analyzer [options]\n");
    printf("Options:\n");
    printf("-h, --help            Display this help message\n");
    printf("-v, --verbose         Enable verbose output\n");
    printf("-s, --sort            Sort the output by size\n");
    printf("-t, --type            Display file type information\n");
    printf("-c, --count           Display the number of files\n");
    printf("-f, --full            Display full path information\n");
    printf("-p, --prefix          Display the file prefix\n");
    printf("-d, --depth           Display the directory depth\n");
    printf("-x, --extension       Display the file extension\n");
}

int main(int argc, char *argv[]) {
    int opt;
    int verbose = 0;
    int sort = 0;
    int type = 0;
    int count = 0;
    int full = 0;
    int prefix = 0;
    int depth = 0;
    int extension = 0;

    while ((opt = getopt(argc, argv, "hvstcdfpx:"))!= -1) {
        switch (opt) {
            case 'h':
                print_usage();
                exit(EXIT_SUCCESS);
            case 'v':
                verbose = 1;
                break;
            case's':
                sort = 1;
                break;
            case 't':
                type = 1;
                break;
            case 'c':
                count = 1;
                break;
            case 'd':
                depth = 1;
                break;
            case 'f':
                full = 1;
                break;
            case 'p':
                prefix = 1;
                break;
            case 'x':
                extension = 1;
                break;
            case '?':
                if (isprint(optopt)) {
                    fprintf(stderr, "Unknown option `-%c'.\n", optopt);
                } else {
                    fprintf(stderr, "Unknown option character `\\x%x'.\n", optopt);
                }
                print_usage();
                exit(EXIT_FAILURE);
        }
    }

    if (argc - optind!= 1) {
        fprintf(stderr, "Usage:./disk_space_analyzer [options] <directory>\n");
        print_usage();
        exit(EXIT_FAILURE);
    }

    char *directory = argv[optind];
    if (directory == NULL || *directory == '\0') {
        fprintf(stderr, "Error: no directory specified\n");
        exit(EXIT_FAILURE);
    }

    DIR *dir;
    struct dirent *entry;
    struct stat st;
    int ret;

    if ((dir = opendir(directory)) == NULL) {
        perror("opendir");
        exit(EXIT_FAILURE);
    }

    if (type) {
        while ((entry = readdir(dir))!= NULL) {
            ret = stat(entry->d_name, &st);
            if (ret == -1) {
                perror("stat");
                exit(EXIT_FAILURE);
            }
            printf("%s %ld\n", entry->d_name, st.st_size);
        }
    } else {
        while ((entry = readdir(dir))!= NULL) {
            if (entry->d_type == DT_DIR) {
                if (depth > 0 && entry->d_name[strlen(entry->d_name)] == '/') {
                    continue;
                }
                if (verbose) {
                    printf("%s/\n", entry->d_name);
                }
                if (prefix) {
                    printf("%s/", entry->d_name);
                }
                if (extension) {
                    printf("%s.%s\n", entry->d_name, entry->d_name + strlen(entry->d_name) - 1);
                } else if (full) {
                    printf("%s/%s\n", entry->d_name, entry->d_name);
                } else {
                    printf("%s\n", entry->d_name);
                }
                if (count) {
                    printf("%d files\n", 1);
                }
            } else if (entry->d_name[0] == '.') {
                continue;
            } else if (count) {
                printf("%d files\n", 1);
            }
        }
    }

    closedir(dir);
    exit(EXIT_SUCCESS);
}