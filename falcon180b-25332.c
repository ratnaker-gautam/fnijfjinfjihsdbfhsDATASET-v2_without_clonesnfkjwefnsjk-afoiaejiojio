//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_SUM_LENGTH 32

int is_hex(char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f');
}

int hex_to_int(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    } else if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    } else if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    } else {
        return -1;
    }
}

int calculate_checksum(char *line, int start_index, int length) {
    int sum = 0;
    for (int i = start_index; i < start_index + length; i++) {
        if (!is_hex(line[i])) {
            return -1;
        }
        sum += hex_to_int(line[i]);
    }
    return sum;
}

int main() {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        int length = strlen(line);
        if (length > 0 && line[0] == ':') {
            int start_index = 1;
            while (is_hex(line[start_index])) {
                start_index++;
            }
            int checksum_length = MAX_SUM_LENGTH - (start_index - 1);
            int checksum = calculate_checksum(line, start_index, checksum_length);
            if (checksum!= -1) {
                printf("Checksum: %X\n", checksum);
            } else {
                printf("Invalid data\n");
            }
        }
    }
    return 0;
}