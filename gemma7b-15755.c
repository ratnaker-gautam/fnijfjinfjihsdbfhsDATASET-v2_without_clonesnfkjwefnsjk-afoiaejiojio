//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>

#define SYSLOG_DIR "/var/log"
#define ALERT_LOG_FILE "alert.log"
#define MONITOR_DIR "/home/user/monitor"
#define EVENT_LOG_FILE "event.log"

int main()
{
    char shell_command[256];
    char log_message[256];
    time_t timestamp;
    struct stat file_stat;

    // Log directory checks
    if (stat(SYSLOG_DIR, NULL) == -1)
    {
        mkdir(SYSLOG_DIR, 0755);
    }

    // Alert log file checks
    if (stat(ALERT_LOG_FILE, NULL) == -1)
    {
        FILE *fp = fopen(ALERT_LOG_FILE, "w");
        fclose(fp);
    }

    // Monitor directory checks
    if (stat(MONITOR_DIR, NULL) == -1)
    {
        mkdir(MONITOR_DIR, 0755);
    }

    // Event log file checks
    if (stat(EVENT_LOG_FILE, NULL) == -1)
    {
        FILE *fp = fopen(EVENT_LOG_FILE, "w");
        fclose(fp);
    }

    // Loop to detect intrusions
    while (1)
    {
        // Get shell command input
        printf("Enter shell command: ");
        fgets(shell_command, 256, stdin);

        // Check for suspicious commands
        if (strstr(shell_command, "rm -rf") || strstr(shell_command, "mv -f") || strstr(shell_command, "cp -r"))
        {
            // Timestamp
            timestamp = time(NULL);

            // Log message
            sprintf(log_message, "Suspicious command detected: %s", shell_command);

            // Write log message to alert log file
            FILE *fp = fopen(ALERT_LOG_FILE, "a");
            fprintf(fp, "%s\n", log_message);
            fclose(fp);

            // Write log message to event log file
            fp = fopen(EVENT_LOG_FILE, "a");
            fprintf(fp, "%s\n", log_message);
            fclose(fp);

            // Display warning message
            printf("Warning: Suspicious command detected. Please investigate.\n");
        }
    }

    return 0;
}