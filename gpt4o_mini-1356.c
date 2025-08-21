//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define BUFFER_SIZE 256

typedef enum {
    INFO,
    WARNING,
    ERROR,
    DEBUG
} LogLevel;

const char* log_level_strings[] = {
    "INFO",
    "WARNING",
    "ERROR",
    "DEBUG"
};

typedef struct {
    FILE *log_file;
    pthread_mutex_t mutex;
} Logger;

void initialize_logger(Logger *logger) {
    logger->log_file = fopen(LOG_FILE, "a");
    if (logger->log_file == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }
    pthread_mutex_init(&logger->mutex, NULL);
}

void close_logger(Logger *logger) {
    fclose(logger->log_file);
    pthread_mutex_destroy(&logger->mutex);
}

void log_event(Logger *logger, LogLevel level, const char *message) {
    time_t now;
    char timestamp[20];
    
    time(&now);
    struct tm *timeinfo = localtime(&now);
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);
    
    pthread_mutex_lock(&logger->mutex);
    fprintf(logger->log_file, "[%s] [%s]: %s\n", timestamp, log_level_strings[level], message);
    fflush(logger->log_file);
    pthread_mutex_unlock(&logger->mutex);
}

void* event_generator(void* arg) {
    Logger *logger = (Logger *)arg;
    const char *messages[] = {
        "System started.",
        "User logged in.",
        "File not found.",
        "Memory allocation successful.",
        "Disk space is low.",
        "User session timeout.",
        "Network connection established.",
        "Unexpected behavior detected.",
        "Service shut down successfully."
    };
    
    for (int i = 0; i < 10; i++) {
        LogLevel level = rand() % 4; // Random log level
        log_event(logger, level, messages[rand() % 9]);
        usleep(500000); // Sleep for 500 milliseconds
    }
    return NULL;
}

void* event_simulator(void* arg) {
    Logger *logger = (Logger *)arg;
    
    for (int i = 0; i < 5; i++) {
        log_event(logger, INFO, "Simulating user interaction.");
        usleep(1000000); // Sleep for 1 second
        log_event(logger, DEBUG, "User interacted with the GUI.");
        usleep(1000000); // Sleep for another 1 second
    }
    return NULL;
}

int main() {
    Logger logger;
    initialize_logger(&logger);
    
    srand((unsigned int)time(NULL)); // Seed for random number generation
    
    pthread_t generator_thread, simulator_thread;

    pthread_create(&generator_thread, NULL, event_generator, (void *)&logger);
    pthread_create(&simulator_thread, NULL, event_simulator, (void *)&logger);
    
    pthread_join(generator_thread, NULL);
    pthread_join(simulator_thread, NULL);
    
    close_logger(&logger);
    printf("Event logging completed successfully.\n");
    
    return 0;
}