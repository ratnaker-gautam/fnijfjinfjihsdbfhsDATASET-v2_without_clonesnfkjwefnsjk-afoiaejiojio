//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define BUF_SIZE 1024

int main() {
    FILE *fp;
    char buf[BUF_SIZE];
    int cnt = 0;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    while (fgets(buf, BUF_SIZE, fp)!= NULL) {
        if (strstr(buf, "cpu")!= NULL) {
            cnt++;
        }
    }

    fclose(fp);

    if (cnt == 0) {
        printf("Error: /proc/stat does not contain cpu statistics.\n");
        exit(1);
    }

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    rewind(fp);

    while (fgets(buf, BUF_SIZE, fp)!= NULL) {
        if (strstr(buf, "cpu")!= NULL) {
            printf("%s", buf);
            break;
        }
    }

    fclose(fp);

    return 0;
}