//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql/mysql.h>
#include <pthread.h>

#define HOST "localhost"
#define USER "root"
#define PASSWORD "your_password"
#define DATABASE "your_database"
#define QUERY_BUFFER_SIZE 256
#define MAX_THREADS 5

typedef struct {
    char query[QUERY_BUFFER_SIZE];
} QueryPayload;

void* execute_query(void* arg) {
    QueryPayload* payload = (QueryPayload*)arg;
    MYSQL *conn;
    MYSQL_RES *res;
    MYSQL_ROW row;

    // Initialize connection
    conn = mysql_init(NULL);
    if (conn == NULL) {
        fprintf(stderr, "mysql_init() failed\n");
        pthread_exit(NULL);
    }

    // Establish connection
    if (mysql_real_connect(conn, HOST, USER, PASSWORD, DATABASE, 0, NULL, 0) == NULL) {
        fprintf(stderr, "mysql_real_connect() failed\n");
        mysql_close(conn);
        pthread_exit(NULL);
    }

    // Execute the query
    if (mysql_query(conn, payload->query)) {
        fprintf(stderr, "mysql_query() failed. Error: %s\n", mysql_error(conn));
        mysql_close(conn);
        pthread_exit(NULL);
    }

    // Retrieve results
    res = mysql_store_result(conn);
    if (res == NULL) {
        fprintf(stderr, "mysql_store_result() failed. Error: %s\n", mysql_error(conn));
        mysql_close(conn);
        pthread_exit(NULL);
    }

    // Print result set
    while ((row = mysql_fetch_row(res)) != NULL) {
        for (int i = 0; i < mysql_num_fields(res); i++) {
            printf("%s ", row[i] ? row[i] : "NULL");
        }
        printf("\n");
    }

    // Cleanup
    mysql_free_result(res);
    mysql_close(conn);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_THREADS];
    QueryPayload payloads[MAX_THREADS];
    int thread_count = 0;

    // Example queries
    const char* queries[] = {
        "SELECT * FROM users WHERE age > 20;",
        "SELECT * FROM products WHERE price < 100.00;",
        "SELECT COUNT(*) FROM orders;",
        "SELECT name FROM categories;",
        "SELECT * FROM user_activity WHERE last_login >= NOW() - INTERVAL 30 DAY;"
    };

    // Create and execute threads
    for (int i = 0; i < MAX_THREADS; i++) {
        if (thread_count >= sizeof(queries) / sizeof(queries[0]))
            break;  // No more queries to execute

        strncpy(payloads[i].query, queries[i], QUERY_BUFFER_SIZE);
        if (pthread_create(&threads[i], NULL, execute_query, (void*)&payloads[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            continue;
        }
        thread_count++;
    }

    // Wait for all threads to complete
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All database queries executed successfully.\n");
    return 0;
}