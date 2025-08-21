//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define IDS_FILE "/tmp/ids.json"
#define IDS_BUFSIZE 1024

typedef struct {
    char *pattern;
    char *description;
} IDS_Rule;

typedef struct {
    IDS_Rule *rules;
    int num_rules;
} IDS_Config;

IDS_Config *ids_config_load(const char *file) {
    IDS_Config *config = NULL;
    int fd = open(file, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return NULL;
    }

    char buf[IDS_BUFSIZE];
    int len = read(fd, buf, IDS_BUFSIZE);
    if (len < 0) {
        perror("read");
        close(fd);
        return NULL;
    }

    close(fd);

    config = malloc(sizeof(IDS_Config));
    if (!config) {
        perror("malloc");
        return NULL;
    }

    config->rules = NULL;
    config->num_rules = 0;

    char *start = buf;
    while (*start) {
        char *end = strchr(start, '\n');
        if (!end) {
            end = buf + strlen(buf);
        }
        *end = '\0';

        char *key = strtok(start, ":");
        char *value = strtok(NULL, "\n");

        if (!strcmp(key, "pattern")) {
            config->rules = realloc(config->rules, (config->num_rules + 1) * sizeof(IDS_Rule));
            if (!config->rules) {
                perror("realloc");
                free(config);
                return NULL;
            }
            config->rules[config->num_rules].pattern = strdup(value);
            config->rules[config->num_rules].description = NULL;
            config->num_rules++;
        } else if (!strcmp(key, "description")) {
            config->rules[config->num_rules - 1].description = strdup(value);
        }

        start = end + 1;
    }

    return config;
}

void ids_config_free(IDS_Config *config) {
    for (int i = 0; i < config->num_rules; i++) {
        free(config->rules[i].pattern);
        free(config->rules[i].description);
    }
    free(config->rules);
    free(config);
}

int ids_detect(IDS_Config *config, const char *data) {
    for (int i = 0; i < config->num_rules; i++) {
        if (strstr(data, config->rules[i].pattern)) {
            return i;
        }
    }
    return -1;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <data>\n", argv[0]);
        return EXIT_FAILURE;
    }

    IDS_Config *config = ids_config_load(IDS_FILE);
    if (!config) {
        fprintf(stderr, "Failed to load IDS config file\n");
        return EXIT_FAILURE;
    }

    int ret = ids_detect(config, argv[1]);
    if (ret < 0) {
        printf("No intrusion detected\n");
    } else {
        printf("Intrusion detected: %s\n", config->rules[ret].description);
    }

    ids_config_free(config);

    return EXIT_SUCCESS;
}