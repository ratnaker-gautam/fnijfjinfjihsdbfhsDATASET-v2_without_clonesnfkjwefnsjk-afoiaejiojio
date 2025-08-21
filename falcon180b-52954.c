//Falcon-180B DATASET v1.0 Category: Database querying ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <mysql/mysql.h>

#define MAX_QUERIES 10
#define MAX_THREADS 5
#define MAX_ROWS 100

typedef struct {
    char *query;
    int row_count;
} Query;

typedef struct {
    Query *queries;
    int num_queries;
    pthread_t threads[MAX_THREADS];
} QueryThread;

void *run_query(void *arg) {
    Query *query = (Query *) arg;
    MYSQL *conn = mysql_init(NULL);
    MYSQL_RES *result = NULL;
    MYSQL_ROW row;
    int num_rows = 0;

    if (!mysql_real_connect(conn, "localhost", "username", "password", "database", 0, NULL, 0)) {
        printf("Error connecting to MySQL: %s\n", mysql_error(conn));
        return NULL;
    }

    if (mysql_query(conn, query->query)) {
        printf("Error executing query: %s\n", mysql_error(conn));
        return NULL;
    }

    result = mysql_store_result(conn);

    while ((row = mysql_fetch_row(result))) {
        num_rows++;
    }

    query->row_count = num_rows;

    mysql_free_result(result);
    mysql_close(conn);

    return NULL;
}

int main() {
    QueryThread thread;
    Query queries[MAX_QUERIES];
    int i;

    thread.queries = queries;
    thread.num_queries = 0;

    for (i = 0; i < MAX_QUERIES; i++) {
        queries[i].query = (char *) malloc(100 * sizeof(char));
        sprintf(queries[i].query, "SELECT * FROM table LIMIT %d", i * MAX_ROWS);
        queries[i].row_count = 0;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&thread.threads[i], NULL, run_query, &queries[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(thread.threads[i], NULL);
    }

    for (i = 0; i < MAX_QUERIES; i++) {
        printf("Query %d returned %d rows\n", i, queries[i].row_count);
    }

    return 0;
}