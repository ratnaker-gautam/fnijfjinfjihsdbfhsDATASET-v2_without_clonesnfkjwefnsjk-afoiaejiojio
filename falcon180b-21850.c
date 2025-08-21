//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdarg.h>

#define LOG_FILE "temperature.log"
#define MAX_LOG_SIZE (1024 * 1024) // 1MB

FILE *log_file = NULL;
char log_buffer[MAX_LOG_SIZE];
size_t log_pos = 0;

void log_init() {
    log_file = fopen(LOG_FILE, "w");
    if (log_file == NULL) {
        fprintf(stderr, "Error: failed to open log file '%s'\n", LOG_FILE);
        exit(EXIT_FAILURE);
    }
}

void log_write(const char *format,...) {
    va_list args;
    va_start(args, format);
    vsnprintf(log_buffer + log_pos, MAX_LOG_SIZE - log_pos, format, args);
    log_pos += strlen(log_buffer + log_pos);
    if (log_pos >= MAX_LOG_SIZE) {
        fwrite(log_buffer, log_pos, 1, log_file);
        log_pos = 0;
    }
    va_end(args);
}

void log_close() {
    if (log_file!= NULL) {
        fwrite(log_buffer, log_pos, 1, log_file);
        fclose(log_file);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <temperature>\n", argv[0]);
        return EXIT_FAILURE;
    }

    double temperature = strtod(argv[1], NULL);

    log_init();

    while (1) {
        time_t now = time(NULL);
        struct tm *tm = localtime(&now);
        char timestamp[64];
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

        log_write("%.2f°C at %s\n", temperature, timestamp);

        temperature += 1.0;
        if (temperature > 50.0) {
            temperature = 20.0;
        }

        sleep(5);
    }

    log_close();

    return EXIT_SUCCESS;
}