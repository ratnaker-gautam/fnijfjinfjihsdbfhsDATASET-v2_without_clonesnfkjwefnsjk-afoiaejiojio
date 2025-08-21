//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRIES 50

typedef struct {
    char ip[16];
    char date[20];
    char time[10];
    char url[100];
} log_entry;

log_entry log[MAX_LOG_ENTRIES];
int num_entries = 0;

void add_log_entry(char* ip, char* date, char* time, char* url) {
    strcpy(log[num_entries].ip, ip);
    strcpy(log[num_entries].date, date);
    strcpy(log[num_entries].time, time);
    strcpy(log[num_entries].url, url);
    num_entries++;
}

void print_log() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s | %s | %s | %s\n", log[i].ip, log[i].date, log[i].time, log[i].url);
    }
}

int main() {
    char buffer[MAX_LOG_SIZE];
    FILE* logfile;

    logfile = fopen("logfile.txt", "r");

    if (logfile == NULL) {
        printf("Error opening logfile.\n");
        exit(1);
    }

    while (fgets(buffer, MAX_LOG_SIZE, logfile)!= NULL) {
        char* ip = strtok(buffer, " ");
        char* date = strtok(NULL, " ");
        char* time = strtok(NULL, " ");
        char* url = strtok(NULL, "\n");

        add_log_entry(ip, date, time, url);
    }

    fclose(logfile);

    int choice;
    while (1) {
        printf("1. Print log\n2. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            print_log();
        } else if (choice == 2) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}