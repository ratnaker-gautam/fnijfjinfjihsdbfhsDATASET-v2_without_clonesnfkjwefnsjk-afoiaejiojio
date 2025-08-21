//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define LOG_FILE "event.log"
#define BUFFER_SIZE 1024

void log_message(char *message) {
    FILE *log_file;
    int log_file_fd;
    time_t current_time;
    struct tm *time_info;
    char time_buffer[80];

    log_file = fopen(LOG_FILE, "a");

    if (log_file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    current_time = time(NULL);
    time_info = localtime(&current_time);

    strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", time_info);

    fprintf(log_file, "%s - %s\n", time_buffer, message);
    fclose(log_file);
}

int main(int argc, char *argv[]) {
    char buffer[BUFFER_SIZE];
    char *message;
    int i;

    umask(0);

    if (access(LOG_FILE, F_OK) != -1) {
        if (mkdir(LOG_FILE, S_IRUSR | S_IWUSR | S_IXUSR | S_IRGRP | S_IROTH) != 0) {
            perror("Error creating log directory");
            exit(EXIT_FAILURE);
        }
    }

    if (open(LOG_FILE, O_WRONLY | O_CREAT | O_APPEND, S_IRUSR | S_IWUSR | S_IXUSR | S_IRGRP | S_IROTH) != 0) {
        perror("Error opening log file for writing");
        exit(EXIT_FAILURE);
    }

    printf("Logging started. Press Ctrl+C to stop.\n");

    while (1) {
        fgets(buffer, BUFFER_SIZE, stdin);
        message = strtok(buffer, "\n");
        log_message(message);
        printf("Message logged: %s\n", message);
    }

    close(open(LOG_FILE, O_RDONLY));
    return 0;
}