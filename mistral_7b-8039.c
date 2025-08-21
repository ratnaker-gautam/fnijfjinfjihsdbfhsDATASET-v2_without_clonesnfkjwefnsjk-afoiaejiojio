//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_LINE_SIZE 4096
#define LOG_FILE "/var/log/app.log"

typedef struct {
    char timestamp[32];
    int pid;
    char message[MAX_LINE_SIZE];
} LogEntry;

int main() {
    int fd, i, j;
    LogEntry entry;

    printf("\n*************************************************\n");
    printf("*                  HAPPY LOG ANALYSIS             *\n");
    printf("*                     v1.0                        *\n");
    printf("*************************************************\n\n");

    fd = open(LOG_FILE, O_RDONLY);
    if (fd < 0) {
        perror("Error opening log file");
        return 1;
    }

    while (read(fd, &entry, sizeof(LogEntry)) > 0) {
        printf("\n[%s] [PID:%d] %s", entry.timestamp, entry.pid, entry.message);
        for (i = 0; entry.message[i] != '\0'; i++) {
            if (entry.message[i] == '[') {
                for (j = i; entry.message[j] != ']'; j++) {
                    if (entry.message[j] == ':') {
                        entry.message[j] = '=';
                    }
                }
                printf("\033[1;33m"); // Set text color to yellow
            } else {
                printf("\033[0m"); // Reset text color to default
            }
            printf("%c", entry.message[i]);
        }
    }

    close(fd);
    return 0;
}