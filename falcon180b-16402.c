//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024

void process_line(char *line) {
    char *ip = strtok(line, " ");
    char *method = strtok(NULL, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, " ");

    printf("IP: %s\n", ip);
    printf("Method: %s\n", method);
    printf("Path: %s\n", path);
    printf("Version: %s\n", version);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <log_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(log_file);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, BUFFER_SIZE, log_file)!= NULL) {
        process_line(buffer);
        fprintf(output_file, "%s", buffer);
    }

    fclose(log_file);
    fclose(output_file);

    return 0;
}