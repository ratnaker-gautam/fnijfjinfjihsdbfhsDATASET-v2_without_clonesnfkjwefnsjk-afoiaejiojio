//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ARGS 100

typedef struct {
    char *name;
    char *value;
} argument_t;

int main(int argc, char *argv[]) {
    int num_args = 0;
    argument_t args[MAX_ARGS];
    char line[MAX_LINE_LENGTH];
    FILE *config_file;
    char *filename = "config.txt";

    if (argc > 1) {
        filename = argv[1];
    }

    config_file = fopen(filename, "r");

    if (config_file == NULL) {
        printf("Error: Could not open configuration file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, config_file)!= NULL) {
        char *pos = strchr(line, '=');
        if (pos!= NULL) {
            *pos = '\0';
            args[num_args].name = strdup(line);
            args[num_args].value = strdup(pos + 1);
            num_args++;
        } else {
            printf("Error: Invalid configuration line: %s\n", line);
        }
    }

    fclose(config_file);

    printf("Configuration:\n");
    for (int i = 0; i < num_args; i++) {
        printf("Name: %s\nValue: %s\n", args[i].name, args[i].value);
    }

    return 0;
}