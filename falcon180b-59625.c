//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: genious
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>

#define BLOCK_SIZE 4096
#define MAX_TEMP 100
#define BLOCK_NUM 100

typedef struct {
    int temp;
    time_t time;
} temp_t;

temp_t temp_array[BLOCK_NUM];
int curr_block = 0;

void init() {
    for (int i = 0; i < BLOCK_NUM; i++) {
        temp_array[i].temp = 0;
        temp_array[i].time = 0;
    }
    curr_block = 0;
}

void insert_temp(int temp) {
    temp_array[curr_block].temp = temp;
    temp_array[curr_block].time = time(NULL);
    curr_block++;
    if (curr_block == BLOCK_NUM) {
        curr_block = 0;
    }
}

void calculate_avg() {
    int sum = 0;
    for (int i = 0; i < BLOCK_NUM; i++) {
        sum += temp_array[i].temp;
    }
    float avg = (float)sum / BLOCK_NUM;
    printf("Average temperature: %.2f\n", avg);
}

void print_temps() {
    for (int i = 0; i < BLOCK_NUM; i++) {
        printf("%.2f - %ld\n", temp_array[i].temp, temp_array[i].time);
    }
}

int main() {
    init();
    int choice;
    do {
        printf("1. Insert temperature\n2. Calculate average temperature\n3. Print temperatures\n4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter temperature: ");
                int temp;
                scanf("%d", &temp);
                insert_temp(temp);
                break;
            case 2:
                calculate_avg();
                break;
            case 3:
                print_temps();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 4);
    return 0;
}