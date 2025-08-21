//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql/mysql.h>
#include <pthread.h>

#define QUERY_SIZE 256
#define MAX_ROWS 10

typedef struct {
    MYSQL *conn;
    char query[QUERY_SIZE];
} QueryTask;

void *execute_query(void *arg) {
    QueryTask *task = (QueryTask *)arg;
    MYSQL_RES *res;
    MYSQL_ROW row;
    
    if (mysql_query(task->conn, task->query)) {
        fprintf(stderr, "Query failed: %s\n", mysql_error(task->conn));
        pthread_exit(NULL);
    }

    res = mysql_store_result(task->conn);
    if (res == NULL) {
        fprintf(stderr, "Could not store result: %s\n", mysql_error(task->conn));
        pthread_exit(NULL);
    }
    
    int num_fields = mysql_num_fields(res);
    while ((row = mysql_fetch_row(res))) {
        for (int i = 0; i < num_fields; i++) {
            printf("%s ", row[i] ? row[i] : "NULL");
        }
        printf("\n");
    }
    
    mysql_free_result(res);
    pthread_exit(NULL);
}

int main() {
    MYSQL *conn;
    const char *host = "localhost";
    const char *user = "root";
    const char *password = "password";
    const char *dbname = "test_db";
    
    conn = mysql_init(NULL);
    if (conn == NULL) {
        fprintf(stderr, "mysql_init() failed\n");
        exit(EXIT_FAILURE);
    }

    if (mysql_real_connect(conn, host, user, password, dbname, 0, NULL, 0) == NULL) {
        fprintf(stderr, "mysql_real_connect() failed\n");
        mysql_close(conn);
        exit(EXIT_FAILURE);
    }

    QueryTask tasks[MAX_ROWS];
    pthread_t threads[MAX_ROWS];

    for (int i = 0; i < MAX_ROWS; i++) {
        snprintf(tasks[i].query, QUERY_SIZE, "SELECT * FROM sample_table LIMIT %d, 1", i);
        tasks[i].conn = conn;

        if (pthread_create(&threads[i], NULL, execute_query, (void *)&tasks[i]) != 0) {
            fprintf(stderr, "Error creating thread for query %d\n", i);
            mysql_close(conn);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < MAX_ROWS; i++) {
        pthread_join(threads[i], NULL);
    }

    mysql_close(conn);
    return 0;
}