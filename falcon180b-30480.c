//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024
#define MAX_PATH 256

typedef struct {
    char source_path[MAX_PATH];
    char dest_path[MAX_PATH];
} Config;

void parse_config(Config *config, char *config_file) {
    FILE *fp = fopen(config_file, "r");
    if (fp == NULL) {
        printf("Error opening config file.\n");
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, BUFFER_SIZE, fp)!= NULL) {
        if (buffer[0] == '#') {
            continue;
        }

        char *token = strtok(buffer, " \t\n");
        if (token == NULL) {
            continue;
        }

        strcpy(config->source_path, token);

        token = strtok(NULL, " \t\n");
        if (token == NULL) {
            continue;
        }

        strcpy(config->dest_path, token);

        break;
    }

    fclose(fp);
}

int main() {
    Config config;
    char config_file[] = "config.txt";

    parse_config(&config, config_file);

    printf("Source path: %s\n", config.source_path);
    printf("Destination path: %s\n", config.dest_path);

    return 0;
}