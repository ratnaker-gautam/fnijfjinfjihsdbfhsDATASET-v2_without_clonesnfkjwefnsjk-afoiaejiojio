//Falcon-180B DATASET v1.0 Category: Database querying ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <mysql/mysql.h>

#define MAX_QUERIES 10
#define MAX_THREADS 5
#define DB_HOST "localhost"
#define DB_USER "root"
#define DB_PASSWORD "password"
#define DB_NAME "test_db"

typedef struct {
    char query[100];
    int result;
} query_t;

void *run_query(void *arg) {
    query_t *query = (query_t *) arg;

    MYSQL *conn = mysql_init(NULL);
    if (!mysql_real_connect(conn, DB_HOST, DB_USER, DB_PASSWORD, DB_NAME, 0, NULL, 0)) {
        fprintf(stderr, "Error connecting to database: %s\n", mysql_error(conn));
        exit(1);
    }

    if (mysql_query(conn, query->query)) {
        fprintf(stderr, "Error executing query: %s\n", mysql_error(conn));
        exit(1);
    }

    MYSQL_RES *result = mysql_store_result(conn);
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result))) {
        query->result = atoi(row[0]);
    }

    mysql_close(conn);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    query_t queries[MAX_QUERIES];

    int i, j;
    for (i = 0; i < MAX_QUERIES; i++) {
        sprintf(queries[i].query, "SELECT SUM(value) FROM table WHERE id = %d", i + 1);
        queries[i].result = 0;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        for (j = 0; j < MAX_QUERIES; j++) {
            if (queries[j].result == 0) {
                pthread_create(&threads[i], NULL, run_query, &queries[j]);
                queries[j].result = -1;
                break;
            }
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < MAX_QUERIES; i++) {
        printf("Query %d result: %d\n", i + 1, queries[i].result);
    }

    return 0;
}