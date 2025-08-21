//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATTERNS 100
#define MAX_PATTERN_LENGTH 100
#define MAX_EVENTS 1000

enum {
    NORMAL = 0,
    ATTACK = 1
};

struct pattern {
    char *str;
    int length;
    int next;
};

struct event {
    int type;
    int data;
};

struct pattern patterns[MAX_PATTERNS];
int num_patterns = 0;
int curr_pattern = 0;

void add_pattern(char *str, int length) {
    if (num_patterns >= MAX_PATTERNS) {
        printf("Error: Maximum number of patterns reached.\n");
        exit(1);
    }
    patterns[num_patterns].str = str;
    patterns[num_patterns].length = length;
    patterns[num_patterns].next = curr_pattern;
    curr_pattern = num_patterns;
    num_patterns++;
}

int match_pattern(char *str, int length) {
    int i = curr_pattern;
    while (i!= -1) {
        if (patterns[i].length == length && strncmp(str, patterns[i].str, length) == 0) {
            return i;
        }
        i = patterns[i].next;
    }
    return -1;
}

void process_event(int type, int data) {
    int i;
    for (i = 0; i < num_patterns; i++) {
        if (match_pattern((char *)&data, sizeof(data))!= -1) {
            printf("Pattern match: %s\n", patterns[i].str);
        }
    }
}

int main() {
    add_pattern("attack", 6);
    add_pattern("hacker", 6);
    add_pattern("intrusion", 9);

    process_event(NORMAL, 0xdeadbeef);
    process_event(ATTACK, 0xcafebabe);

    return 0;
}