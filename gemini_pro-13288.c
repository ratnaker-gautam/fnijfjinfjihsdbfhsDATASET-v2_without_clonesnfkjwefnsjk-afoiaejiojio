//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/reboot.h>
#include <sys/time.h>

static int curr_time_ms()
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000 + tv.tv_usec / 1000;
}

static void async_reboot(void)
{
    pid_t pid = fork();
    if (pid == 0) {
        execl("/sbin/reboot", "reboot", NULL);
        _exit(127);
    }
    int status;
    waitpid(pid, &status, 0);
}

static void forced_reboot(void)
{
    reboot(RB_AUTOBOOT);
}

static void normal_reboot(void)
{
    reboot(RB_POWER_OFF);
}

static void timed_reboot(int delay_ms)
{
    int curr_time = curr_time_ms();
    while (curr_time_ms() < curr_time + delay_ms) {
        usleep(1000);
    }
    async_reboot();
}

static void reboot_callback(void)
{
    fprintf(stderr, "Rebooting now! Goodbye cruel world!\n");
}

int main(int argc, char *argv[])
{
    int opt;
    int delay_ms = 0;
    int async = 0;
    int forced = 0;
    int timed = 0;
    while ((opt = getopt(argc, argv, "adtfr")) != -1) {
        switch (opt) {
            case 'a':
                async = 1;
                break;
            case 'd':
                delay_ms = atoi(optarg);
                timed = 1;
                break;
            case 't':
                timed = 1;
                break;
            case 'f':
                forced = 1;
                break;
            case 'r':
                atexit(reboot_callback);
                break;
        }
    }

    if (async) {
        async_reboot();
    } else if (forced) {
        forced_reboot();
    } else if (timed) {
        timed_reboot(delay_ms);
    } else {
        normal_reboot();
    }

    return 0;
}