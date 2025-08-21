//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_MAX_SIZE 1024
#define LOG_FILE "event.log"

typedef struct {
    char time[20];
    char level[10];
    char message[LOG_MAX_SIZE];
} LogEvent;

void log_event(char *level, char *message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    time_t now;
    struct tm *tm_info;
    LogEvent event;

    if (log_file == NULL) {
        printf("Could not open log file: %s\n", LOG_FILE);
        return;
    }

    time(&now);
    tm_info = localtime(&now);

    strftime(event.time, sizeof(event.time), "%Y-%m-%d %H:%M:%S", tm_info);
    strcpy(event.level, level);
    strcpy(event.message, message);

    fwrite(&event, sizeof(LogEvent), 1, log_file);
    fclose(log_file);

    printf("[*] Logged event: Level: %s, Time: %s, Message: %s\n", level, event.time, message);
}

void info_logger(char *message) {
    log_event("INFO", message);
}

void warning_logger(char *message) {
    log_event("WARNING", message);
}

void error_logger(char *message) {
    log_event("ERROR", message);
}

int main() {
    srand(time(NULL));
    int i;

    printf("\n====== Exciting Event Logger ======\n");

    for (i = 0; i < 10; i++) {
        int random_num = rand() % 3;
        char *message;

        switch (random_num) {
            case 0:
                message = "A new user has registered!";
                info_logger(message);
                break;
            case 1:
                message = "A user tried to login with incorrect credentials.";
                warning_logger(message);
                break;
            case 2:
                message = "An unexpected error occurred: The database is on fire!";
                error_logger(message);
                break;
        }
    }

    printf("\n====== Logging completed! ======\n");
    return 0;
}