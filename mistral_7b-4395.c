//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CHAR 256
#define BUFFER_SIZE 1024

struct char_count {
    char key;
    int count;
};

void process_file(FILE *fp, struct char_count *count_array, int size) {
    char buffer[BUFFER_SIZE];
    int i;

    while (fgets(buffer, BUFFER_SIZE, fp)) {
        for (i = 0; i < size; i++) {
            if (buffer[i] != EOF && isalpha(buffer[i])) {
                count_array[i].key = tolower(buffer[i]);
                count_array[i].count++;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    struct char_count count_array[MAX_CHAR];
    int i, size;

    if (argc != 2) {
        printf("Usage : %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file : %s\n", argv[1]);
        return 1;
    }

    size = 0;
    memset(count_array, 0, sizeof(struct char_count) * MAX_CHAR);

    process_file(fp, count_array, MAX_CHAR);
    fclose(fp);

    printf("Character frequencies:\n");
    for (i = 0; i < MAX_CHAR; i++) {
        if (isalpha(count_array[i].key)) {
            printf("%c : %d\n", count_array[i].key, count_array[i].count);
        }
    }

    return 0;
}