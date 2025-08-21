//Falcon-180B DATASET v1.0 Category: Educational ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_NUM 100
#define MAX_LEN 1000

typedef struct {
    int num;
    char *str;
} Data;

Data data[MAX_NUM];

void init(void) {
    int i;
    for (i = 0; i < MAX_NUM; i++) {
        data[i].num = rand() % MAX_NUM;
        data[i].str = malloc(MAX_LEN * sizeof(char));
        sprintf(data[i].str, "Data %d", data[i].num);
    }
}

void sort(void) {
    int i, j;
    char temp[MAX_LEN];
    for (i = 0; i < MAX_NUM - 1; i++) {
        for (j = 0; j < MAX_NUM - 1 - i; j++) {
            if (data[j].num > data[j + 1].num) {
                strcpy(temp, data[j].str);
                data[j].str = data[j + 1].str;
                data[j + 1].str = temp;
            }
        }
    }
}

void print(void) {
    int i;
    for (i = 0; i < MAX_NUM; i++) {
        printf("%s %d\n", data[i].str, data[i].num);
    }
}

int main(void) {
    int i;
    srand(time(NULL));
    init();
    printf("Unsorted:\n");
    print();
    sort();
    printf("Sorted:\n");
    print();
    return 0;
}