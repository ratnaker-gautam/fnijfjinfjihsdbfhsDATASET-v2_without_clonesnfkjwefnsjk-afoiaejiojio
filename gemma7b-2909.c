//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: careful
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_LOG_SIZE 1024

char log[MAX_LOG_SIZE];

void log_event(char *event)
{
    int remaining_space = MAX_LOG_SIZE - strlen(log);

    if (remaining_space < strlen(event))
    {
        log_clear();
    }

    strcat(log, event);
    log[strlen(log) - 1] = '\n';
}

void log_clear()
{
    memset(log, 0, MAX_LOG_SIZE);
}

void monitor_files()
{
    char filename[256];

    printf("Enter filename: ");
    scanf("%s", filename);

    if (stat(filename, NULL) == 0)
    {
        log_event("File exists");
    }
    else
    {
        log_event("File does not exist");
    }
}

int main()
{
    log_clear();

    while (1)
    {
        monitor_files();
        sleep(1);
    }

    return 0;
}