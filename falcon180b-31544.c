//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_KEYWORDS 10
#define MAX_KEYWORD_LEN 32

typedef struct {
    char *keyword;
    int (*callback)(char *data);
} keyword_t;

int count_callback(char *data) {
    int count = 0;
    char *p = strtok(data, " ");
    while (p!= NULL) {
        count++;
        p = strtok(NULL, " ");
    }
    return count;
}

int sum_callback(char *data) {
    int sum = 0;
    char *p = strtok(data, " ");
    while (p!= NULL) {
        sum += atoi(p);
        p = strtok(NULL, " ");
    }
    return sum;
}

int average_callback(char *data) {
    int sum = 0;
    int count = 0;
    char *p = strtok(data, " ");
    while (p!= NULL) {
        sum += atoi(p);
        count++;
        p = strtok(NULL, " ");
    }
    return sum / count;
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char *p;
    int i;

    keyword_t keywords[] = {
        {"count", count_callback},
        {"sum", sum_callback},
        {"average", average_callback}
    };

    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        for (i = 0; i < MAX_KEYWORDS; i++) {
            p = strstr(line, keywords[i].keyword);
            if (p!= NULL) {
                (*keywords[i].callback)(p);
                break;
            }
        }
    }

    fclose(fp);
    return 0;
}