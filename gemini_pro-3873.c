//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: synchronous
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <sys/types.h>
#include <sys/syscall.h>
#include <sys/eventfd.h>
#include <sys/sysinfo.h>
#include <signal.h>
#include <assert.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>

#define EVENT_FD_SIZE 64

#define LOG_LEVEL_FATAL    0x01
#define LOG_LEVEL_ERROR    0x02
#define LOG_LEVEL_WARN     0x04
#define LOG_LEVEL_INFO     0x08
#define LOG_LEVEL_DEBUG    0x10
#define LOG_LEVEL_VERBOSE  0x20

#define LOG_LEVEL_COLOR_FATAL    "\x1b[31m"
#define LOG_LEVEL_COLOR_ERROR    "\x1b[31m"
#define LOG_LEVEL_COLOR_WARN     "\x1b[33m"
#define LOG_LEVEL_COLOR_INFO     "\x1b[32m"
#define LOG_LEVEL_COLOR_DEBUG    "\x1b[35m"
#define LOG_LEVEL_COLOR_VERBOSE  "\x1b[36m"
#define LOG_LEVEL_COLOR_RESET    "\x1b[0m"

#define LOG_LEVEL_STRING_FATAL    "FATAL"
#define LOG_LEVEL_STRING_ERROR    "ERROR"
#define LOG_LEVEL_STRING_WARN     "WARN"
#define LOG_LEVEL_STRING_INFO     "INFO"
#define LOG_LEVEL_STRING_DEBUG    "DEBUG"
#define LOG_LEVEL_STRING_VERBOSE  "VERBOSE"

static int log_level = LOG_LEVEL_INFO;
static int event_fd;

static void sigint_handler(int sig)
{
    (void)sig;
    eventfd_write(event_fd, 1);
}

static void *logger_thread(void *arg)
{
    (void)arg;
    struct sysinfo info;
    char buf[1024];

    while (1) {
        uint64_t value;
        ssize_t n;

        n = read(event_fd, &value, sizeof(value));
        if (n != sizeof(value)) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        if (value == 0) {
            continue;
        }

        if (value == 1) {
            break;
        }

        sysinfo(&info);

        snprintf(buf, sizeof(buf), "[%s] %s [pid=%d, uptime=%ld, loadavg={%ld, %ld, %ld}] %s\n",
                 ctime(&info.uptime),
                 LOG_LEVEL_COLOR_RESET,
                 getpid(),
                 info.uptime,
                 info.loads[0] / 65536,
                 info.loads[1] / 65536,
                 info.loads[2] / 65536,
                 buf);

        write(STDERR_FILENO, buf, strlen(buf));
    }

    return NULL;
}

int main(int argc, char *argv[])
{
    int opt;
    pthread_t logger_thread_id;

    while ((opt = getopt(argc, argv, "l:")) != -1) {
        switch (opt) {
        case 'l':
            if (strcmp(optarg, "fatal") == 0) {
                log_level = LOG_LEVEL_FATAL;
            } else if (strcmp(optarg, "error") == 0) {
                log_level = LOG_LEVEL_ERROR;
            } else if (strcmp(optarg, "warn") == 0) {
                log_level = LOG_LEVEL_WARN;
            } else if (strcmp(optarg, "info") == 0) {
                log_level = LOG_LEVEL_INFO;
            } else if (strcmp(optarg, "debug") == 0) {
                log_level = LOG_LEVEL_DEBUG;
            } else if (strcmp(optarg, "verbose") == 0) {
                log_level = LOG_LEVEL_VERBOSE;
            } else {
                fprintf(stderr, "Invalid log level: %s\n", optarg);
                exit(EXIT_FAILURE);
            }
            break;
        default:
            fprintf(stderr, "Usage: %s [-l log_level]\n", argv[0]);
            exit(EXIT_FAILURE);
        }
    }

    signal(SIGINT, sigint_handler);

    event_fd = eventfd(EVENT_FD_SIZE, 0);
    if (event_fd == -1) {
        perror("eventfd");
        exit(EXIT_FAILURE);
    }

    if (pthread_create(&logger_thread_id, NULL, logger_thread, NULL) != 0) {
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    while (1) {
        char buf[1024];
        ssize_t n;

        n = read(STDIN_FILENO, buf, sizeof(buf));
        if (n == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        } else if (n == 0) {
            break;
        }

        if (log_level & LOG_LEVEL_FATAL) {
            fprintf(stderr, "%s%s%s\n", LOG_LEVEL_COLOR_FATAL, LOG_LEVEL_STRING_FATAL, LOG_LEVEL_COLOR_RESET);
        }
        if (log_level & LOG_LEVEL_ERROR) {
            fprintf(stderr, "%s%s%s\n", LOG_LEVEL_COLOR_ERROR, LOG_LEVEL_STRING_ERROR, LOG_LEVEL_COLOR_RESET);
        }
        if (log_level & LOG_LEVEL_WARN) {
            fprintf(stderr, "%s%s%s\n", LOG_LEVEL_COLOR_WARN, LOG_LEVEL_STRING_WARN, LOG_LEVEL_COLOR_RESET);
        }
        if (log_level & LOG_LEVEL_INFO) {
            fprintf(stderr, "%s%s%s\n", LOG_LEVEL_COLOR_INFO, LOG_LEVEL_STRING_INFO, LOG_LEVEL_COLOR_RESET);
        }
        if (log_level & LOG_LEVEL_DEBUG) {
            fprintf(stderr, "%s%s%s\n", LOG_LEVEL_COLOR_DEBUG, LOG_LEVEL_STRING_DEBUG, LOG_LEVEL_COLOR_RESET);
        }
        if (log_level & LOG_LEVEL_VERBOSE) {
            fprintf(stderr, "%s%s%s\n", LOG_LEVEL_COLOR_VERBOSE, LOG_LEVEL_STRING_VERBOSE, LOG_LEVEL_COLOR_RESET);
        }

        write(event_fd, buf, n);
    }

    close(event_fd);

    pthread_join(logger_thread_id, NULL);

    return 0;
}