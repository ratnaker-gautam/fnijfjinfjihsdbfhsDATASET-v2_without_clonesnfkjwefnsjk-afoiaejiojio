//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_LINE_LENGTH 500
#define MAX_DETECTIONS 100

struct detection {
    char *word;
    int count;
};

struct detection detections[MAX_DETECTIONS];
int num_detections = 0;

void add_detection(char *word) {
    if (num_detections >= MAX_DETECTIONS) {
        printf("Error: maximum number of detections reached\n");
        exit(1);
    }
    detections[num_detections].word = strdup(word);
    detections[num_detections].count = 1;
    num_detections++;
}

void print_detections() {
    for (int i = 0; i < num_detections; i++) {
        printf("%s: %d\n", detections[i].word, detections[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Error: could not open file\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        char *word = strtok(line, " \t\r\n");
        while (word!= NULL) {
            if (strlen(word) > MAX_WORD_LENGTH) {
                printf("Warning: word '%s' is too long\n", word);
            } else {
                add_detection(word);
            }
            word = strtok(NULL, " \t\r\n");
        }
    }

    print_detections();

    fclose(file);
    return 0;
}