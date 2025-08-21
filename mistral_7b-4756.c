//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAGIC_NUMBER 0xDEADBEEF

typedef struct {
    char ip[16];
    int hits;
} visitor;

void process_line(char *line, visitor *visitors) {
    char ip[16];
    char *token;
    int index = 0;

    memset(ip, 0, sizeof(ip));

    token = strtok(line, " ");
    strncpy(ip, token, sizeof(ip) - 1);

    // Perform some curious magic on the IP address
    for (int i = 0; i < strlen(ip); i++) {
        ip[i] = toupper(ip[i]) ^ 0x2A;
    }

    for (int i = 0; i < strlen(ip); i++) {
        if (ip[i] >= 'A' && ip[i] <= 'Z') {
            index += ip[i] - 'A' + 1;
        } else if (ip[i] == '.') {
            index *= 26;
        }
    }

    visitors[index].hits++;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (!log_file) {
        perror("Error opening logfile");
        return 1;
    }

    visitor *visitors = calloc(26 * 26 * 26, sizeof(visitor));
    if (!visitors) {
        perror("Error allocating memory for visitors");
        fclose(log_file);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, log_file)) {
        process_line(line, visitors);
    }

    fclose(log_file);

    printf("Logomancy results:\n");
    for (int i = 0; i < 26 * 26 * 26; i++) {
        if (visitors[i].hits > 0) {
            printf("%s: %d hits\n", visitors[i].ip, visitors[i].hits);
        }
    }

    free(visitors);

    return 0;
}