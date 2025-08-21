//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 1024

typedef struct {
    time_t timestamp;
    char entry[ENTRY_SIZE];
} entry_t;

int main() {
    char filename[100] = "diary.txt";
    int fd, i, j, found = 0;
    entry_t entries[MAX_ENTRIES];
    char input[ENTRY_SIZE];
    time_t current_time;

    fd = open(filename, O_RDWR | O_CREAT, 0644);
    if (fd == -1) {
        printf("Failed to open file.\n");
        return 1;
    }

    time(&current_time);
    struct tm *current_tm = localtime(&current_time);
    strftime(input, ENTRY_SIZE, "New entry on %A, %B %d, %Y at %I:%M %p\n", current_tm);
    write(fd, input, strlen(input));

    while (1) {
        printf("Enter an entry (or type 'quit' to exit):\n");
        fgets(input, ENTRY_SIZE, stdin);

        if (strcmp(input, "quit") == 0) {
            break;
        }

        for (i = 0; i < MAX_ENTRIES; i++) {
            if (entries[i].timestamp == 0) {
                entries[i].timestamp = time(NULL);
                strcpy(entries[i].entry, input);
                write(fd, input, strlen(input));
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("Maximum number of entries reached.\n");
        }
    }

    close(fd);
    return 0;
}