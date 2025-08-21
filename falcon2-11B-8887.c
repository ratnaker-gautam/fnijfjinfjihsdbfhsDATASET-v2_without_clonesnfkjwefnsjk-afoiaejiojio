//Falcon2-11B DATASET v1.0 Category: Disk space analyzer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    DIR *dir;
    struct dirent *entry;
    struct stat s;

    if (argc!= 2)
    {
        fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
        return 1;
    }

    dir = opendir(argv[1]);
    if (!dir)
    {
        perror("opendir");
        return 1;
    }

    while ((entry = readdir(dir))!= NULL)
    {
        if (entry->d_type == DT_DIR)
        {
            printf("%s\n", entry->d_name);
            stat(entry->d_name, &s);
            if (S_ISDIR(s.st_mode))
            {
                disk_usage_recursive(entry->d_name);
            }
        }
    }

    closedir(dir);
    return 0;
}

void disk_usage_recursive(const char *path)
{
    DIR *dir;
    struct dirent *entry;
    struct stat s;

    dir = opendir(path);
    if (!dir)
    {
        perror("opendir");
        return;
    }

    while ((entry = readdir(dir))!= NULL)
    {
        if (entry->d_type == DT_DIR)
        {
            printf("%s\n", entry->d_name);
            stat(entry->d_name, &s);
            if (S_ISDIR(s.st_mode))
            {
                disk_usage_recursive(entry->d_name);
            }
        }
    }

    closedir(dir);
}