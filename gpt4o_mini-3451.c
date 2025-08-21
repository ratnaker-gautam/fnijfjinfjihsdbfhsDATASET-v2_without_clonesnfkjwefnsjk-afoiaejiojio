//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 512
#define ERROR_LOG "ERROR"
#define WARN_LOG "WARNING"
#define INFO_LOG "INFO"
#define DEBUG_LOG "DEBUG"

typedef struct {
    int error_count;
    int warning_count;
    int info_count;
    int debug_count;
} LogStats;

void initialize_log_stats(LogStats *stats) {
    stats->error_count = 0;
    stats->warning_count = 0;
    stats->info_count = 0;
    stats->debug_count = 0;
}

void analyze_log_line(const char *line, LogStats *stats) {
    if (strstr(line, ERROR_LOG)) {
        stats->error_count++;
    } else if (strstr(line, WARN_LOG)) {
        stats->warning_count++;
    } else if (strstr(line, INFO_LOG)) {
        stats->info_count++;
    } else if (strstr(line, DEBUG_LOG)) {
        stats->debug_count++;
    }
}

void print_log_stats(const LogStats *stats) {
    printf("\n*** Log Analysis Summary ***\n");
    printf("⏰ Errors: %d\n", stats->error_count);
    printf("⚠️ Warnings: %d\n", stats->warning_count);
    printf("ℹ️ Info: %d\n", stats->info_count);
    printf("🛠️ Debug: %d\n", stats->debug_count);
    printf("********************************\n");
}

void read_log_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    LogStats stats;
    initialize_log_stats(&stats);

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        analyze_log_line(line, &stats);
    }

    fclose(file);
    print_log_stats(&stats);
}

void artistic_goodbye() {
    printf("\n🌟 Thank you for using the Log Analyzer! 🌟\n");
    printf("May your days be free of bugs and your logs be clear!\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    read_log_file(argv[1]);
    artistic_goodbye();

    return EXIT_SUCCESS;
}