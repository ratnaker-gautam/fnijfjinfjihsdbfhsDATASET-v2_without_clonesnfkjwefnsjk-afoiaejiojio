//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_LINE_LENGTH 256
#define MAX_ROWS 100
#define CSV_FILE "data.csv"

typedef struct {
    char name[50];
    int age;
} Person;

typedef struct {
    Person persons[MAX_ROWS];
    int person_count;
    pthread_mutex_t lock;
} DataBuffer;

DataBuffer data_buffer;

void* read_csv(void* arg) {
    FILE* file = fopen(CSV_FILE, "r");
    if (!file) {
        perror("Could not open CSV file");
        pthread_exit(NULL);
    }

    char line[MAX_LINE_LENGTH];
    int count = 0;

    while (fgets(line, sizeof(line), file) && count < MAX_ROWS) {
        char* token = strtok(line, ",");
        if (token) {
            strcpy(data_buffer.persons[count].name, token);
            token = strtok(NULL, ",");
            if (token) {
                data_buffer.persons[count].age = atoi(token);
                count++;
            }
        }
    }
    fclose(file);

    pthread_mutex_lock(&data_buffer.lock);
    data_buffer.person_count = count;
    pthread_mutex_unlock(&data_buffer.lock);

    pthread_exit(NULL);
}

void* calculate_average_age(void* arg) {
    pthread_mutex_lock(&data_buffer.lock);
    int total_age = 0;
    for (int i = 0; i < data_buffer.person_count; i++) {
        total_age += data_buffer.persons[i].age;
    }
    float average_age = (data_buffer.person_count > 0) ? (float)total_age / data_buffer.person_count : 0;
    pthread_mutex_unlock(&data_buffer.lock);

    printf("Average Age: %.2f\n", average_age);
    pthread_exit(NULL);
}

int main() {
    pthread_t reader_thread, average_thread;
    data_buffer.person_count = 0;
    pthread_mutex_init(&data_buffer.lock, NULL);

    pthread_create(&reader_thread, NULL, read_csv, NULL);
    pthread_join(reader_thread, NULL);  // Ensure CSV reading is complete before moving on

    pthread_create(&average_thread, NULL, calculate_average_age, NULL);
    pthread_join(average_thread, NULL); // Wait for average calculation to complete

    pthread_mutex_destroy(&data_buffer.lock);
    return 0;
}