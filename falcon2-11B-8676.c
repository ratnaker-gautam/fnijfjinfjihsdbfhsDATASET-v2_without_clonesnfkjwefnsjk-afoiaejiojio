//Falcon2-11B DATASET v1.0 Category: Antivirus scanner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>

struct fileinfo {
    char file_name[256];
    int file_size;
};

struct fileinfo get_file_info(const char* path) {
    struct stat file_stat;
    struct fileinfo info;
    int ret = stat(path, &file_stat);

    if (ret == 0) {
        sprintf(info.file_name, "%s", path);
        info.file_size = file_stat.st_size;
    } else {
        info.file_name[0] = '\0';
        info.file_size = 0;
    }

    return info;
}

void scan_files(const char* path) {
    DIR* dir = opendir(path);
    if (dir!= NULL) {
        struct dirent* ent;
        while ((ent = readdir(dir))!= NULL) {
            struct stat file_stat;
            int ret = stat(ent->d_name, &file_stat);

            if (ret == 0 && S_ISREG(file_stat.st_mode)) {
                struct fileinfo info = get_file_info(ent->d_name);
                if (info.file_size > 0 && info.file_size < 1024) {
                    // Virus found
                }
            }
        }
        closedir(dir);
    }
}

int main() {
    scan_files("/path/to/your/directory");
    return 0;
}