//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <syslog.h>
#include <time.h>
#include <string.h>
#include <pthread.h>

#define BUFFER_SIZE 4096

void system_logger(int priority, const char *format, ...)
{
    va_list args;
    char buffer[BUFFER_SIZE];
    struct tm *tm_info;
    time_t timestamp;

    // Get the current time
    time(&timestamp);
    tm_info = localtime(&timestamp);

    // Format the log message
    va_start(args, format);
    vsnprintf(buffer, BUFFER_SIZE, format, args);
    va_end(args);

    // Log the message to syslog
    openlog("my_app", LOG_PID | LOG_CONS, LOG_USER);
    syslog(priority, "%s: %s", asctime(tm_info), buffer);
    closelog();
}

void *thread_func(void *arg)
{
    int i;

    for (i = 0; i < 10; i++)
    {
        system_logger(LOG_INFO, "Thread: %d, Iteration: %d", (int)arg, i);
        sleep(1);
    }

    return NULL;
}

int main(int argc, char **argv)
{
    int err;
    pthread_t threads[10];

    // Create 10 threads
    for (int i = 0; i < 10; i++)
    {
        err = pthread_create(&threads[i], NULL, thread_func, (void *)i);
        if (err != 0)
        {
            perror("pthread_create");
            return EXIT_FAILURE;
        }
    }

    // Join the threads
    for (int i = 0; i < 10; i++)
    {
        pthread_join(threads[i], NULL);
    }

    return EXIT_SUCCESS;
}