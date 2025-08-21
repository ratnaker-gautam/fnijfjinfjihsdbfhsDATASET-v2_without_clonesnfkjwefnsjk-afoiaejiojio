//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void add_event(char *key, char *value) {
    event_t *event = &events[num_events];
    strcpy(event->key, key);
    strcpy(event->value, value);
    num_events++;
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("%s: %s\n", events[i].key, events[i].value);
    }
}

void analyze_log(char *log_file) {
    FILE *fp = fopen(log_file, "r");
    if (fp == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *key = strtok(line, ": ");
        char *value = strtok(NULL, ":");
        if (key!= NULL && value!= NULL) {
            add_event(key, value);
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s log_file\n", argv[0]);
        exit(1);
    }

    analyze_log(argv[1]);
    print_events();

    return 0;
}