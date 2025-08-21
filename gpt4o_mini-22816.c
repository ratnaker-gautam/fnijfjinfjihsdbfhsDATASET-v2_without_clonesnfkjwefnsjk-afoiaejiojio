//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_USERS 10
#define MAX_DATA_LENGTH 100
#define DATA_FILE "user_data.txt"

typedef struct {
    int id;
    char data[MAX_DATA_LENGTH];
} User;

User users[MAX_USERS];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *collect_data(void *arg) {
    User *user = (User *)arg;
    printf("User %d: Enter some data: ", user->id);
    fgets(user->data, MAX_DATA_LENGTH, stdin);
    
    // Remove newline character from the data
    user->data[strcspn(user->data, "\n")] = 0;

    // Lock mutex before writing to file
    pthread_mutex_lock(&mutex);
    
    FILE *file = fopen(DATA_FILE, "a");
    if (file != NULL) {
        fprintf(file, "User %d: %s\n", user->id, user->data);
        fclose(file);
    } else {
        perror("Error opening file");
    }

    pthread_mutex_unlock(&mutex);
    return NULL;
}

void aggregate_data() {
    printf("\nAggregated Data:\n");
    FILE *file = fopen(DATA_FILE, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_DATA_LENGTH + 20]; // Buffer to read each line
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    
    fclose(file);
}

int main() {
    pthread_t threads[MAX_USERS];
    
    // Initialize user data
    for (int i = 0; i < MAX_USERS; i++) {
        users[i].id = i + 1;
        sprintf(users[i].data, "No data collected yet.");
    }

    // Collect data from multiple users concurrently
    for (int i = 0; i < MAX_USERS; i++) {
        pthread_create(&threads[i], NULL, collect_data, (void *)&users[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < MAX_USERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Aggregate data collected in the file
    aggregate_data();

    return 0;
}