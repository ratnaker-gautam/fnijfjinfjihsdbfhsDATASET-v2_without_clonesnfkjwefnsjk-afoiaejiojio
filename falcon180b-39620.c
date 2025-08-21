//Falcon-180B DATASET v1.0 Category: Disk space analyzer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/statvfs.h>

#define MB (1024*1024)

struct dirent *readdir(DIR *dir);
void print_files(char *path, long long totalsize);
void print_space_usage(char *path, long long totalsize);

int main(int argc, char **argv)
{
    if(argc!= 2)
    {
        printf("Usage: %s <directory>\n", argv[0]);
        exit(1);
    }

    char *dir = argv[1];
    DIR *d;
    struct dirent *dirp;
    d = opendir(dir);

    if(d == NULL)
    {
        printf("Error opening directory %s\n", dir);
        exit(1);
    }

    long long totalsize = 0;

    while((dirp = readdir(d))!= NULL)
    {
        if(dirp->d_type == DT_REG)
        {
            totalsize += dirp->d_off;
        }
    }

    closedir(d);

    print_space_usage(dir, totalsize);

    return 0;
}

struct dirent *readdir(DIR *dir)
{
    return readdir(dir);
}

void print_files(char *path, long long totalsize)
{
    printf("Files in %s:\n", path);
    printf("Total size: %.2f MB\n\n", (float)totalsize/MB);
}

void print_space_usage(char *path, long long totalsize)
{
    printf("Disk space usage in %s:\n", path);
    printf("Total size: %.2f MB\n", (float)totalsize/MB);
}