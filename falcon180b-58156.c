//Falcon-180B DATASET v1.0 Category: System administration ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define MAX_LINE 1024

typedef struct {
    char *key;
    char *value;
} Config;

int main(int argc, char **argv) {
    char *filename = "config.txt";
    char line[MAX_LINE];
    Config configs[10];
    int count = 0;

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Failed to open config file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE, fp)!= NULL) {
        char *key = strtok(line, "=");
        char *value = strtok(NULL, "\n");

        if (key == NULL || value == NULL) {
            printf("Invalid line format: %s\n", line);
            continue;
        }

        configs[count].key = strdup(key);
        configs[count].value = strdup(value);
        count++;
    }

    fclose(fp);

    printf("Configurations:\n");
    for (int i = 0; i < count; i++) {
        printf("%s=%s\n", configs[i].key, configs[i].value);
    }

    return 0;
}