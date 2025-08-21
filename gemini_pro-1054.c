//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>
#include <errno.h>

#define PS_CMD "ps -eo pid,ppid,comm,stat,vsz,rss,cpu"

typedef struct {
    int pid;
    int ppid;
    char comm[256];
    char stat;
    int vsz;
    int rss;
    float cpu;
} process_info;

typedef struct {
    int fd;
    char buf[4096];
    size_t buf_len;
    process_info *processes;
    int num_processes;
} ps_stream;

static int ps_stream_init(ps_stream *stream) {
    int fd = open("/proc/stat", O_RDONLY);
    if (fd == -1) {
        return -1;
    }
    stream->fd = fd;
    stream->buf_len = 0;
    stream->processes = NULL;
    stream->num_processes = 0;
    return 0;
}

static void ps_stream_destroy(ps_stream *stream) {
    if (stream->fd != -1) {
        close(stream->fd);
    }
    if (stream->processes != NULL) {
        free(stream->processes);
    }
}

static int ps_stream_read(ps_stream *stream) {
    int n = read(stream->fd, stream->buf + stream->buf_len, sizeof(stream->buf) - stream->buf_len);
    if (n == -1) {
        return -1;
    }
    stream->buf_len += n;
    return n;
}

static int ps_stream_process(ps_stream *stream) {
    char *line = stream->buf;
    while (line != NULL) {
        char *end = strchr(line, '\n');
        if (end == NULL) {
            break;
        }
        *end = '\0';
        process_info *process = malloc(sizeof(process_info));
        if (process == NULL) {
            return -1;
        }
        int n = sscanf(line, "%d %d %s %c %d %d %f", &process->pid, &process->ppid, process->comm, &process->stat, &process->vsz, &process->rss, &process->cpu);
        if (n != 7) {
            free(process);
            return -1;
        }
        stream->processes = realloc(stream->processes, (stream->num_processes + 1) * sizeof(process_info));
        if (stream->processes == NULL) {
            free(process);
            return -1;
        }
        stream->processes[stream->num_processes] = *process;
        stream->num_processes++;
        line = end + 1;
    }
    memmove(stream->buf, line, stream->buf_len - (line - stream->buf));
    stream->buf_len -= line - stream->buf;
    return 0;
}

static int ps_stream_watch(ps_stream *stream) {
    while (1) {
        int n = ps_stream_read(stream);
        if (n == -1) {
            return -1;
        }
        if (n == 0) {
            break;
        }
        if (ps_stream_process(stream) == -1) {
            return -1;
        }
    }
    return 0;
}

static int ps_stream_print(ps_stream *stream) {
    for (int i = 0; i < stream->num_processes; i++) {
        process_info *process = &stream->processes[i];
        printf("%d %d %s %c %d %d %.2f\n", process->pid, process->ppid, process->comm, process->stat, process->vsz, process->rss, process->cpu);
    }
    return 0;
}

int main(int argc, char *argv[]) {
    ps_stream stream;
    if (ps_stream_init(&stream) == -1) {
        perror("ps_stream_init");
        return 1;
    }
    if (ps_stream_watch(&stream) == -1) {
        perror("ps_stream_watch");
        ps_stream_destroy(&stream);
        return 1;
    }
    if (ps_stream_print(&stream) == -1) {
        perror("ps_stream_print");
        ps_stream_destroy(&stream);
        return 1;
    }
    ps_stream_destroy(&stream);
    return 0;
}