//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct log_entry {
    char timestamp[32];
    char ip[20];
    char method[8];
    char path[128];
    char status[4];
    char size[16];
} log_entry;

void parse_log(FILE *fp, log_entry *entry) {
    char line[1024];
    char *token;
    int field = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        token = strtok(line, " ");
        if (token != NULL) {
            strcpy(entry->timestamp, token);
            token = strtok(NULL, " ");
            if (token != NULL) {
                strcpy(entry->ip, token);
                token = strtok(NULL, " ");
                if (token != NULL) {
                    strcpy(entry->method, token);
                    token = strtok(NULL, " ");
                    if (token != NULL) {
                        strcpy(entry->path, token);
                        token = strtok(NULL, " ");
                        if (token != NULL) {
                            strcpy(entry->status, token);
                            token = strtok(NULL, " ");
                            if (token != NULL) {
                                strcpy(entry->size, token);
                            } else {
                                entry->size[0] = '\0';
                            }
                            printf("%s %s %s %s %s %s\n", entry->timestamp, entry->ip, entry->method, entry->path, entry->status, entry->size);
                            memset(entry, 0, sizeof(log_entry));
                        } else {
                            entry->path[0] = '\0';
                        }
                    } else {
                        entry->method[0] = '\0';
                    }
                } else {
                    entry->ip[0] = '\0';
                }
            } else {
                entry->timestamp[0] = '\0';
            }
        }
    }
}

int main(int argc, char **argv) {
    FILE *fp;
    log_entry entry;

    if (argc != 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening logfile");
        return 1;
    }

    parse_log(fp, &entry);

    fclose(fp);
    return 0;
}