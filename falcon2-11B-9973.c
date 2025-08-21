//Falcon2-11B DATASET v1.0 Category: System boot optimizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>

int main() {
    char filename[] = "/boot/grub/grub.cfg";
    FILE *fp;
    char line[128];
    char *temp, *cp;
    int i, fd, len, l;

    if ((fd = open(filename, O_RDONLY)) < 0) {
        perror("open");
        exit(1);
    }

    if ((len = lseek(fd, 0, SEEK_END)) < 0) {
        perror("lseek");
        exit(1);
    }

    lseek(fd, 0, SEEK_SET);

    while ((l = read(fd, line, 128)) > 0) {
        for (i = 0; i < l; i++) {
            if (line[i] == '&') {
                cp = line + i + 1;
                if ((temp = strchr(cp, '='))!= NULL)
                    *temp = '\0';
                else
                    temp = cp;
                if ((temp = strstr(cp, "timeout"))!= NULL)
                    *temp = '1';
                else if ((temp = strstr(cp, "hidden"))!= NULL)
                    *temp = '0';
                else
                    temp = cp;
                line[i] = '&';
            }
        }
        write(1, line, l);
    }

    close(fd);
    return 0;
}