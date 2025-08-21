//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024

void print_csv_row(char* row[], int len) {
    for (int i = 0; i < len; i++) {
        printf("%s,", row[i]);
    }
    printf("\n");
}

int main(int argc, char** argv) {
    FILE* fp;
    char line[MAX_LINE_LEN];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", argv[1]);
        exit(2);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char* row[MAX_LINE_LEN];
        char* delim = ",";
        char* current_pos = line;
        int count = 0;

        while (current_pos!= NULL) {
            if (*current_pos == '\n' || *current_pos == '\r') {
                break;
            }

            if (*current_pos == delim) {
                row[count++] = strdup(current_pos);
                delim = ",";
                current_pos = strchr(current_pos, delim);
                if (current_pos == NULL) {
                    current_pos = line;
                }
            } else {
                current_pos++;
            }
        }

        row[count] = NULL;
        print_csv_row(row, count);
    }

    fclose(fp);
    return 0;
}