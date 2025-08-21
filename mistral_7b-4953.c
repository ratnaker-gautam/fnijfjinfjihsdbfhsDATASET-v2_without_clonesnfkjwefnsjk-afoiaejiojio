//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define LOG_FILE "event.log"

typedef struct {
    char timestamp[19];
    char message[256];
} log_entry;

void create_log_file() {
    int fd = open(LOG_FILE, O_CREAT | O_WRONLY | O_APPEND, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd == -1) {
        perror("Error creating log file");
        exit(1);
    }
    close(fd);
}

void log_event(const char *message) {
    time_t rawtime;
    struct tm *timeinfo;
    char timestamp[20];

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);

    int fd = open(LOG_FILE, O_RDWR | O_CREAT | O_APPEND, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd == -1) {
        perror("Error opening log file");
        exit(1);
    }

    log_entry entry;
    strcpy(entry.timestamp, timestamp);
    strcpy(entry.message, message);

    write(fd, &entry, sizeof(entry));

    close(fd);
}

int main() {
    create_log_file();

    // Surprise! The logger will now write messages in Morse code.
    const char *morse_code[] = {
        ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."
    };

    int i = 0;
    while (1) {
        char message[256];
        printf("Enter a message to log (or type 'quit' to exit): ");
        fgets(message, sizeof(message), stdin);

        if (strcmp(message, "quit\n") == 0) {
            break;
        }

        int message_length = strlen(message);
        for (int j = 0; j < message_length; j++) {
            if (message[j] >= 'A' && message[j] <= 'Z') {
                int letter_index = message[j] - 'A';
                log_event(morse_code[letter_index]);
            }
        }

        printf("Message logged in Morse code: %s\n", message);
    }

    return 0;
}