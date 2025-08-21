//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/sysinfo.h>

#define MAX_LINE_LEN 1024

struct sysinfo_ex {
    long uptime;             /* Seconds since boot */
    unsigned long loads[3];       /* 1, 5, and 15 minute load averages */
    unsigned long totalram;     /* Total usable physical memory size */
    unsigned long freeram;      /* Available physical memory size */
    unsigned long sharedram;    /* Amount of shared memory */
    unsigned long bufferram;    /* Memory used by buffers */
    unsigned long totalswap;    /* Total size of swap space */
    unsigned long freeswap;     /* Amount of free swap space */
    unsigned short procs;       /* Number of current processes */
    unsigned short pad;         /* For padding purposes */
    unsigned long totalhigh;    /* Total high memory size */
    unsigned long freehigh;     /* Available high memory size */
    unsigned int mem_unit;     /* Memory unit size in bytes */
    char _f[20 - sizeof(int)]; /* Padding to 64 bytes */
};

int main(int argc, char *argv[]) {
    int fd;
    struct sysinfo_ex info;
    char line[MAX_LINE_LEN];
    char *p;
    int i;

    /* Open the /proc/sysinfo file */
    if ((fd = open("/proc/sysinfo", O_RDONLY)) == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    /* Read the file into a buffer */
    if (read(fd, line, MAX_LINE_LEN) == -1) {
        perror("read");
        close(fd);
        return EXIT_FAILURE;
    }

    /* Close the file */
    close(fd);

    /* Parse the file */
    p = line;
    for (i = 0; i < sizeof(info) / sizeof(long); i++) {
        info.loads[i] = strtol(p, &p, 10);
    }

    /* Print the results */
    printf("Uptime: %ld seconds\n", info.uptime);
    printf("Load averages: %.2f, %.2f, %.2f\n",
           info.loads[0] / 1000.0, info.loads[1] / 1000.0, info.loads[2] / 1000.0);
    printf("Total RAM: %ld MB\n", info.totalram / 1024 / 1024);
    printf("Free RAM: %ld MB\n", info.freeram / 1024 / 1024);
    printf("Shared RAM: %ld MB\n", info.sharedram / 1024 / 1024);
    printf("Buffer RAM: %ld MB\n", info.bufferram / 1024 / 1024);
    printf("Total swap space: %ld MB\n", info.totalswap / 1024 / 1024);
    printf("Free swap space: %ld MB\n", info.freeswap / 1024 / 1024);
    printf("Number of processes: %d\n", info.procs);

    return EXIT_SUCCESS;
}