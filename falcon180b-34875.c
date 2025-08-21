//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/statvfs.h>

#define MB (1024 * 1024)

static int usage(char *filename)
{
    struct statvfs buf;
    if (statvfs(filename, &buf)!= 0) {
        return -1;
    }
    return buf.f_blocks * buf.f_frsize / MB;
}

int main()
{
    int i, max_pid = 0;
    FILE *fp;
    char line[1024];
    char *token;
    char pid_str[16];
    int pid, usage_kb;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Cannot open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        if (token!= NULL && strcmp(token, "VmSize:") == 0) {
            token = strtok(NULL, " ");
            if (token!= NULL) {
                sscanf(token, "%d", &usage_kb);
                printf("RAM usage: %d KB\n", usage_kb);
            }
            break;
        }
    }

    fclose(fp);

    fp = fopen("/proc/meminfo", "r");
    if (fp == NULL) {
        printf("Error: Cannot open /proc/meminfo\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "MemTotal")!= NULL) {
            token = strtok(line, " ");
            if (token!= NULL) {
                sscanf(token, "%d", &usage_kb);
            }
        } else if (strstr(line, "MemFree")!= NULL) {
            token = strtok(NULL, " ");
            if (token!= NULL) {
                sscanf(token, "%d", &usage_kb);
            }
        }
    }

    fclose(fp);

    printf("Total memory: %d KB\n", usage_kb);
    printf("Free memory: %d KB\n", usage_kb - (max_pid * 1024));

    return 0;
}