//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define MAX_RULES 100
#define MAX_RULE_LEN 100

struct rule {
    char *pattern;
    char *action;
};

struct rule rules[MAX_RULES];
int num_rules = 0;

void load_rules(char *filename) {
    FILE *fp;
    char line[MAX_RULE_LEN];

    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, MAX_RULE_LEN, fp) != NULL) {
        char *pattern, *action;

        pattern = strtok(line, ":");
        if (pattern == NULL) {
            continue;
        }

        action = strtok(NULL, "\n");
        if (action == NULL) {
            continue;
        }

        rules[num_rules].pattern = strdup(pattern);
        rules[num_rules].action = strdup(action);
        num_rules++;
    }

    fclose(fp);
}

int match_rule(char *pattern, char *data) {
    int i;

    for (i = 0; i < strlen(pattern); i++) {
        if (pattern[i] == '*') {
            continue;
        }

        if (pattern[i] != data[i]) {
            return 0;
        }
    }

    return 1;
}

void handle_intrusion(char *action) {
    printf("Intrusion detected! Action: %s\n", action);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    int fd;
    char buf[1024];
    int i;

    if (argc < 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    load_rules("rules.txt");

    while (read(fd, buf, sizeof(buf)) > 0) {
        for (i = 0; i < num_rules; i++) {
            if (match_rule(rules[i].pattern, buf)) {
                handle_intrusion(rules[i].action);
            }
        }
    }

    close(fd);

    return 0;
}