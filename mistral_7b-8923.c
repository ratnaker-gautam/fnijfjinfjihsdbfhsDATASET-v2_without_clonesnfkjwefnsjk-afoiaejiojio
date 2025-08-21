//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define TABLE_SIZE 101
typedef struct {
    char ip[16];
    int count;
} LogEntry;

LogEntry table[TABLE_SIZE];

void init_table() {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        table[i].count = 0;
        memset(table[i].ip, 0, sizeof(table[i].ip));
    }
}

int hash(char *str) {
    int hash = 0, i = 0;
    while (str[i]) {
        hash += toupper((unsigned char)str[i++]);
    }
    return hash % TABLE_SIZE;
}

void analyze_log(char *filename) {
    FILE *file;
    char line[1024];
    char ip[16];
    int index;

    file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    init_table();

    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%s %s %s", ip, NULL, NULL);
        index = hash(ip);
        strcpy(table[index].ip, ip);
        table[index].count++;
    }

    fclose(file);

    printf("Analyzed log file %s\n", filename);
    printf("Total unique IP addresses: %d\n", TABLE_SIZE);
    printf("IP addresses and their access count:\n");

    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        if (table[i].count > 0) {
            printf("%s: %d\n", table[i].ip, table[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    analyze_log(argv[1]);

    return 0;
}