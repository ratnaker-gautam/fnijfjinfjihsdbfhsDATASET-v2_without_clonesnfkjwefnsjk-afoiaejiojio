//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: intelligent
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <stddef.h>

#define NULL (void *) 0

typedef struct timeval timeval;
typedef unsigned long long uint64;
typedef long long int64;
typedef unsigned long uint32;
typedef long int32;

int str2long(const char *str, int32 *v)
{
    while (*str == ' ')
        str++;
    if (!(*str >= '0' && *str <= '9'))
        return -1;
    *v = 0;
    while (*str >= '0' && *str <= '9')
    {
        *v *= 10;
        *v += *str - '0';
        str++;
    }
    return 0;
}

int str2uint(const char *str, uint32 *v)
{
    while (*str == ' ')
        str++;
    if (!(*str >= '0' && *str <= '9'))
        return -1;
    *v = 0;
    while (*str >= '0' && *str <= '9')
    {
        *v *= 10;
        *v += *str - '0';
        str++;
    }
    return 0;
}

uint64 get_tick()
{
    timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000 * 1000 + tv.tv_usec;
}

int fgets_line(FILE *f, char *buf, int sz, int64 *ln_len)
{
    int cc;
    *ln_len = 0;
    while (sz-- > 1 && (cc = fgetc(f)) != EOF)
    {
        if (cc == '\n')
            break;
        *buf++ = cc;
        (*ln_len)++;
    }
    *buf = '\0';
    return cc == EOF ? -1 : 0;
}

int main(void)
{
    FILE *f;
    uint64 tick1, tick2;
    int32 c_hz = 100, cnt_hz;
    uint32 process_idle_hz, total_hz, total_idle_hz;
    char line[4096];
    int64 ln_len;
    if ((f = fopen("/proc/stat", "r")) == NULL)
    {
        fprintf(stderr, "Failed to open /proc/stat\n");
        return -1;
    }
    while (1)
    {
        if (fgets_line(f, line, sizeof(line) - 1, &ln_len) < 0)
        {
            fprintf(stderr, "Failed to read line from /proc/stat\n");
            fclose(f);
            return -1;
        }
        if (str2long(line + 5, &cnt_hz) < 0)
        {
            fprintf(stderr, "Invalid line from /proc/stat\n");
            fclose(f);
            return -1;
        }
        if (cnt_hz < 0 || cnt_hz > 100)
        {
            fprintf(stderr, "Invalid cnt_hz from /proc/stat\n");
            fclose(f);
            return -1;
        }
        if (fseek(f, 0LL, SEEK_SET) < 0)
        {
            fprintf(stderr, "Failed to seek to the beginning of /proc/stat\n");
            fclose(f);
            return -1;
        }
        tick1 = get_tick();
        sleep(1);
        tick2 = get_tick();
        if (fgets_line(f, line, sizeof(line) - 1, &ln_len) < 0)
        {
            fprintf(stderr, "Failed to read line from /proc/stat\n");
            fclose(f);
            return -1;
        }
        if (str2uint(line + 14, &total_hz) < 0)
        {
            fprintf(stderr, "Invalid total_hz from /proc/stat\n");
            fclose(f);
            return -1;
        }
        if (str2uint(line + 41, &process_idle_hz) < 0)
        {
            fprintf(stderr, "Invalid process_idle_hz from /proc/stat\n");
            fclose(f);
            return -1;
        }
        if (str2uint(line + 47, &total_idle_hz) < 0)
        {
            fprintf(stderr, "Invalid total_idle_hz from /proc/stat\n");
            fclose(f);
            return -1;
        }
        if (total_idle_hz > total_hz)
        {
            fprintf(stderr, "Invalid total_idle_hz from /proc/stat\n");
            fclose(f);
            return -1;
        }
        if (process_idle_hz > total_idle_hz)
        {
            fprintf(stderr, "Invalid process_idle_hz from /proc/stat\n");
            fclose(f);
            return -1;
        }
        printf("CPU usage: %3d%% (user:%2d%% system:%2d%% nice:%d%% iowait:%2d%% irq:%2d%% softirq:%%2d)\n", (int)((100 * ((total_hz - total_idle_hz) - (process_idle_hz - cnt_hz))) / (tick2 - tick1)), (int)((100 * (total_hz - total_idle_hz)) / (tick2 - tick1)), (int)((100 * (process_idle_hz - cnt_hz)) / (tick2 - tick1)), 0, 0, 0, 0);
    }
    fclose(f);
    return 0;
}