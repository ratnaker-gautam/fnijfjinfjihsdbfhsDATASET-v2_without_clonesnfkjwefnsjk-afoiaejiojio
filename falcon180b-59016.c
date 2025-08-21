//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATA_SIZE 1024
#define MAX_DATA_NUM 10

typedef struct {
    char data[MAX_DATA_SIZE];
    int size;
} Data;

Data data_pool[MAX_DATA_NUM];
int data_count = 0;

void init_data() {
    for (int i = 0; i < MAX_DATA_NUM; i++) {
        data_pool[i].size = 0;
    }
    data_count = 0;
}

void add_data(char* str) {
    for (int i = 0; i < data_count; i++) {
        if (data_pool[i].size == MAX_DATA_SIZE) {
            printf("Error: Data buffer overflow.\n");
            exit(1);
        }
    }
    strncpy(data_pool[data_count].data, str, MAX_DATA_SIZE);
    data_pool[data_count].size = strlen(str);
    data_count++;
}

void show_data() {
    for (int i = 0; i < data_count; i++) {
        printf("Data %d: %s\n", i, data_pool[i].data);
    }
}

void main() {
    init_data();

    add_data("Hello, world!");
    add_data("This is a test.");

    show_data();

    add_data("Too long data that will cause buffer overflow.");
    show_data();

    return 0;
}