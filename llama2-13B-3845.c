//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define DIARY_SIZE 1000
#define ENTRY_SIZE 256

// Global variables
char diary[DIARY_SIZE][ENTRY_SIZE];
int curr_entry = 0;

void init_diary() {
    for (int i = 0; i < DIARY_SIZE; i++) {
        for (int j = 0; j < ENTRY_SIZE; j++) {
            diary[i][j] = '.';
        }
    }
}

void add_entry(const char* entry) {
    int len = strlen(entry);
    for (int i = 0; i < len; i++) {
        diary[curr_entry][i] = entry[i];
    }
    curr_entry++;
    if (curr_entry == DIARY_SIZE) {
        curr_entry = 0;
    }
}

void print_diary() {
    for (int i = 0; i < DIARY_SIZE; i++) {
        for (int j = 0; j < ENTRY_SIZE; j++) {
            printf("%c", diary[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_diary();

    // Generate random entries
    for (int i = 0; i < 10; i++) {
        char entry[ENTRY_SIZE];
        for (int j = 0; j < ENTRY_SIZE; j++) {
            entry[j] = 'a' + (rand() % 26);
        }
        add_entry(entry);
    }

    // Print diary
    print_diary();

    return 0;
}