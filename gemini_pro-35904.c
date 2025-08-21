//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>

#define BUF_SIZE 1024

typedef struct {
    char *buf;
    size_t len;
    size_t cap;
} buffer_t;

typedef struct {
    buffer_t *buf;
    int fd;
    pid_t pid;
    int status;
} child_t;

void buffer_init(buffer_t *buf) {
    buf->buf = NULL;
    buf->len = 0;
    buf->cap = 0;
}

void buffer_free(buffer_t *buf) {
    if (buf->buf) {
        free(buf->buf);
        buf->buf = NULL;
    }
    buf->len = 0;
    buf->cap = 0;
}

int buffer_append(buffer_t *buf, const char *str, size_t len) {
    if (len == 0) {
        return 0;
    }

    if (buf->len + len > buf->cap) {
        size_t new_cap = buf->cap * 2;
        if (new_cap < buf->len + len) {
            new_cap = buf->len + len;
        }
        char *new_buf = realloc(buf->buf, new_cap);
        if (!new_buf) {
            return -1;
        }
        buf->buf = new_buf;
        buf->cap = new_cap;
    }

    memcpy(buf->buf + buf->len, str, len);
    buf->len += len;

    return 0;
}

int child_init(child_t *child, const char *cmd) {
    buffer_init(&child->buf);
    child->fd = -1;
    child->pid = -1;
    child->status = -1;

    child->fd = open("/tmp/child.out", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (child->fd == -1) {
        return -1;
    }

    child->pid = fork();
    if (child->pid == -1) {
        close(child->fd);
        return -1;
    }

    if (child->pid == 0) {
        dup2(child->fd, 1);
        close(child->fd);
        execlp(cmd, cmd, NULL);
        perror("execlp");
        exit(1);
    }

    return 0;
}

int child_wait(child_t *child) {
    int status;

    if (child->pid == -1) {
        return -1;
    }

    if (waitpid(child->pid, &status, WNOHANG) == 0) {
        return 0;
    }

    child->status = status;
    child->pid = -1;
    close(child->fd);

    return 1;
}

int child_get_output(child_t *child, buffer_t *buf) {
    int ret;
    char buf2[BUF_SIZE];

    if (child->fd == -1) {
        return -1;
    }

    while ((ret = read(child->fd, buf2, sizeof(buf2))) > 0) {
        if (buffer_append(buf, buf2, ret) != 0) {
            return -1;
        }
    }

    if (ret == -1 && errno != EAGAIN) {
        return -1;
    }

    return 0;
}

int child_free(child_t *child) {
    if (child->pid != -1) {
        kill(child->pid, SIGTERM);
    }
    buffer_free(&child->buf);
    return 0;
}

int main(int argc, char **argv) {
    child_t child;
    buffer_t buf;
    int ret;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <command>\n", argv[0]);
        return 1;
    }

    buffer_init(&buf);

    if (child_init(&child, argv[1]) != 0) {
        fprintf(stderr, "Failed to initialize child process\n");
        return 1;
    }

    while ((ret = child_wait(&child)) == 0) {
        if (child_get_output(&child, &buf) != 0) {
            fprintf(stderr, "Failed to get output from child process\n");
            child_free(&child);
            return 1;
        }
    }

    if (ret == -1) {
        fprintf(stderr, "Failed to wait for child process\n");
        child_free(&child);
        return 1;
    }

    if (child.status != 0) {
        fprintf(stderr, "Child process exited with status %d\n", child.status);
        child_free(&child);
        return 1;
    }

    printf("%.*s", (int)buf.len, buf.buf);

    buffer_free(&buf);
    child_free(&child);

    return 0;
}