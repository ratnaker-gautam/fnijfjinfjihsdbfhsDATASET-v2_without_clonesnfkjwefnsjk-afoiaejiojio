//Falcon-180B DATASET v1.0 Category: Database querying ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <mysql/mysql.h>

#define MAX_QUERY_LENGTH 1000
#define MAX_RESULT_LENGTH 10000
#define NUM_THREADS 5

// Struct to hold thread data
typedef struct {
    pthread_t thread_id;
    int thread_num;
    char query[MAX_QUERY_LENGTH];
} ThreadData;

// Function to execute a query and print the results
void *execute_query(void *data) {
    ThreadData *thread_data = (ThreadData *) data;
    char result[MAX_RESULT_LENGTH];
    int result_len;

    // Connect to the database
    MYSQL *conn = mysql_init(NULL);
    if (!mysql_real_connect(conn, "localhost", "username", "password", "database_name", 0, NULL, 0)) {
        printf("Error connecting to database: %s\n", mysql_error(conn));
        exit(1);
    }

    // Execute the query
    if (mysql_query(conn, thread_data->query)) {
        printf("Error executing query: %s\n", mysql_error(conn));
        exit(1);
    }

    // Get the results
    if ((result_len = mysql_store_result(conn)) > 0) {
        while ((result_len = mysql_fetch_row(conn)) > 0) {
            printf("Thread %d result: %s\n", thread_data->thread_num, result);
        }
    } else {
        printf("No results found for thread %d\n", thread_data->thread_num);
    }

    // Close the connection
    mysql_close(conn);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        sprintf(data[i].query, "SELECT * FROM table_name WHERE id = %d", i+1);
        data[i].thread_num = i+1;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, execute_query, &data[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}