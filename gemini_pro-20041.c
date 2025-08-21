//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/file.h>
#include <utmpx.h>
#include <dirent.h>

// process viewer max buffer
#define MAX_VIEWER_BUF_SIZE 16384
// process viewer max line count
#define MAX_VIEWER_LINE_COUNT 256
// process viewer max process count
#define MAX_VIEWER_PROCESS_COUNT 1024

// process viewer structure
typedef struct _viewer_process_t {
    int pid;
    char name[16];
    char state;
    int ppid;
    int pgid;
    int session;
    int tty;
    int time;
    int utime;
    int stime;
    long int cutime;
    long int cstime;
    long int rusage;
    int rss;
    int vsz;
    int fault;
    int swap;
    int priority;
    int nice;
    int rtprio;
    long int start;
} viewer_process_t;

// process viewer context structure
typedef struct _viewer_context_t {
    int fd;
    char buf[MAX_VIEWER_BUF_SIZE];
    char *ptr;
    int line;
    int process_count;
    viewer_process_t *processes[MAX_VIEWER_PROCESS_COUNT];
} viewer_context_t;

// process viewer function prototypes
int viewer_init(viewer_context_t *ctx, const char *path);
void viewer_cleanup(viewer_context_t *ctx);
int viewer_read(viewer_context_t *ctx);
int viewer_parse_line(viewer_context_t *ctx, char *line);
void viewer_output(viewer_context_t *ctx);

// process viewer main function
int main(int argc, char **argv) {
    // create process viewer context
    viewer_context_t ctx;
    memset(&ctx, 0, sizeof(ctx));

    // initialize process viewer
    if (viewer_init(&ctx, "/proc") != 0) {
        fprintf(stderr, "viewer_init() failed\n");
        return EXIT_FAILURE;
    }

    // read process viewer data
    if (viewer_read(&ctx) != 0) {
        fprintf(stderr, "viewer_read() failed\n");
        return EXIT_FAILURE;
    }

    // output process viewer data
    viewer_output(&ctx);

    // cleanup process viewer
    viewer_cleanup(&ctx);

    return EXIT_SUCCESS;
}

// initialize process viewer
int viewer_init(viewer_context_t *ctx, const char *path) {
    // open process viewer directory
    ctx->fd = open(path, O_RDONLY | O_DIRECTORY);
    if (ctx->fd == -1) {
        return -1;
    }

    // initialize process viewer buffer
    ctx->ptr = ctx->buf;

    // initialize process viewer line count
    ctx->line = 0;

    // initialize process viewer process count
    ctx->process_count = 0;

    return 0;
}

// cleanup process viewer
void viewer_cleanup(viewer_context_t *ctx) {
    // close process viewer directory
    close(ctx->fd);

    // free process viewer processes
    int i;
    for (i = 0; i < ctx->process_count; i++) {
        free(ctx->processes[i]);
    }
}

// read process viewer data
int viewer_read(viewer_context_t *ctx) {
    // read process viewer directory
    int r;
    while ((r = read(ctx->fd, ctx->buf, MAX_VIEWER_BUF_SIZE)) > 0) {
        // parse process viewer data
        char *ptr = ctx->buf;
        while (ptr < ctx->buf + r) {
            // find end of line
            char *eol = strchr(ptr, '\n');
            if (eol == NULL) {
                break;
            }

            // parse process viewer line
            *eol = '\0';
            if (viewer_parse_line(ctx, ptr) != 0) {
                return -1;
            }

            // advance process viewer pointer
            ptr = eol + 1;
        }

        // shift process viewer buffer
        memmove(ctx->buf, ptr, r - (ptr - ctx->buf));
        ctx->ptr = ctx->buf + r - (ptr - ctx->buf);
    }

    return 0;
}

// parse process viewer line
int viewer_parse_line(viewer_context_t *ctx, char *line) {
    // skip empty lines
    if (line[0] == '\0') {
        return 0;
    }

    // allocate process viewer process
    viewer_process_t *process = malloc(sizeof(viewer_process_t));
    if (process == NULL) {
        return -1;
    }

    // parse process viewer process
    sscanf(line, "%d %s %c %d %d %d %d %d %d %d %ld %ld %ld %d %d %d %d %d %d %d %ld",
        &process->pid,
        process->name,
        &process->state,
        &process->ppid,
        &process->pgid,
        &process->session,
        &process->tty,
        &process->time,
        &process->utime,
        &process->stime,
        &process->cutime,
        &process->cstime,
        &process->rusage,
        &process->rss,
        &process->vsz,
        &process->fault,
        &process->swap,
        &process->priority,
        &process->nice,
        &process->rtprio,
        &process->start);

    // add process viewer process
    ctx->processes[ctx->process_count++] = process;

    // increment process viewer line count
    ctx->line++;

    return 0;
}

// output process viewer data
void viewer_output(viewer_context_t *ctx) {
    // output process viewer header
    printf("%-5s %-8s %-2s %-5s %-5s %-5s %-5s %-5s %-5s %-5s %-5s %-5s %-5s %-5s %-5s %-5s %-5s %-5s %-5s %-5s %-5s\n",
        "PID",
        "NAME",
        "STATE",
        "PPID",
        "PGID",
        "SESSION",
        "TTY",
        "TIME",
        "UTIME",
        "STIME",
        "CUTIME",
        "CSTIME",
        "RUSAGE",
        "RSS",
        "VSZ",
        "FAULT",
        "SWAP",
        "PRIORITY",
        "NICE",
        "RTPRIO",
        "START");

    // output process viewer processes
    int i;
    for (i = 0; i < ctx->process_count; i++) {
        viewer_process_t *process = ctx->processes[i];
        printf("%-5d %-8s %-2s %-5d %-5d %-5d %-5d %-5d %-5d %-5d %-5ld %-5ld %-5ld %-5d %-5d %-5d %-5d %-5d %-5d %-5d %-5ld\n",
            process->pid,
            process->name,
            &process->state,
            process->ppid,
            process->pgid,
            process->session,
            process->tty,
            process->time,
            process->utime,
            process->stime,
            process->cutime,
            process->cstime,
            process->rusage,
            process->rss,
            process->vsz,
            process->fault,
            process->swap,
            process->priority,
            process->nice,
            process->rtprio,
            process->start);
    }
}