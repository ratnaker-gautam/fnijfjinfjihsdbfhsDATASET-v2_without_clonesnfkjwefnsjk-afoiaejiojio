//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_LOG_SIZE 1024

typedef struct {
    int num_entries;
    int total_size;
    int avg_size;
} LogStats;

LogStats analyze_log(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    LogStats stats;
    int num_entries = 0;
    int total_size = 0;
    int line_size = 0;
    char line[MAX_LOG_SIZE];

    while (fgets(line, sizeof(line), file)!= NULL) {
        num_entries++;
        line_size = strlen(line);
        total_size += line_size;
    }

    stats.num_entries = num_entries;
    stats.total_size = total_size;
    stats.avg_size = (total_size / num_entries);

    fclose(file);

    return stats;
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    LogStats stats = analyze_log(argv[1]);

    printf("Log file '%s' contains %d entries of average size %d bytes.\n", argv[1], stats.num_entries, stats.avg_size);

    return 0;
}