//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>

#define MAX_RULES 100
#define MAX_EVENTS 1000
#define MAX_SIZE 1024

typedef struct {
    char *pattern;
    char *action;
} rule_t;

typedef struct {
    time_t timestamp;
    char *source;
    char *destination;
    char *data;
} event_t;

rule_t rules[MAX_RULES];
event_t events[MAX_EVENTS];

int num_rules = 0;
int num_events = 0;

int load_rules(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    char line[MAX_SIZE];
    while (fgets(line, MAX_SIZE, fp) != NULL) {
        char *pattern = strtok(line, " ");
        char *action = strtok(NULL, "\n");

        if (pattern == NULL || action == NULL) {
            continue;
        }

        rules[num_rules].pattern = strdup(pattern);
        rules[num_rules].action = strdup(action);
        num_rules++;
    }

    fclose(fp);

    return 0;
}

int load_events(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    char line[MAX_SIZE];
    while (fgets(line, MAX_SIZE, fp) != NULL) {
        char *timestamp = strtok(line, " ");
        char *source = strtok(NULL, " ");
        char *destination = strtok(NULL, " ");
        char *data = strtok(NULL, "\n");

        if (timestamp == NULL || source == NULL || destination == NULL || data == NULL) {
            continue;
        }

        events[num_events].timestamp = atoi(timestamp);
        events[num_events].source = strdup(source);
        events[num_events].destination = strdup(destination);
        events[num_events].data = strdup(data);
        num_events++;
    }

    fclose(fp);

    return 0;
}

int match_rule(rule_t *rule, event_t *event) {
    if (strstr(event->data, rule->pattern) != NULL) {
        return 1;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <rules file> <events file>\n", argv[0]);
        return -1;
    }

    if (load_rules(argv[1]) != 0) {
        printf("Error loading rules file.\n");
        return -1;
    }

    if (load_events(argv[2]) != 0) {
        printf("Error loading events file.\n");
        return -1;
    }

    for (int i = 0; i < num_events; i++) {
        for (int j = 0; j < num_rules; j++) {
            if (match_rule(&rules[j], &events[i])) {
                printf("Event %d matched rule %d: %s\n", i, j, rules[j].action);
            }
        }
    }

    return 0;
}