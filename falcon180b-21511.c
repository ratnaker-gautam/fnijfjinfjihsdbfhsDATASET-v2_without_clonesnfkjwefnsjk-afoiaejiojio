//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql/mysql.h>

#define MAX_THREADS 10
#define MAX_QUERY_LENGTH 1000

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

struct query {
    char query[MAX_QUERY_LENGTH];
    int result;
};

void *run_query(void *arg) {
    struct query *query = (struct query *) arg;
    MYSQL *conn = mysql_init(NULL);
    if (mysql_real_connect(conn, "localhost", "username", "password", "database_name", 0, NULL, 0) == NULL) {
        printf("Error connecting to database: %s\n", mysql_error(conn));
        exit(1);
    }
    if (mysql_query(conn, query->query)) {
        printf("Error executing query: %s\n", mysql_error(conn));
        exit(1);
    }
    MYSQL_RES *result = mysql_store_result(conn);
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result))!= NULL) {
        printf("%s\n", row[0]);
    }
    mysql_free_result(result);
    mysql_close(conn);
    query->result = 1;
    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i, j;
    char queries[MAX_THREADS][MAX_QUERY_LENGTH];

    for (i = 0; i < MAX_THREADS; i++) {
        sprintf(queries[i], "SELECT * FROM table_name WHERE id = %d", i + 1);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        struct query query;
        strcpy(query.query, queries[i]);
        pthread_create(&threads[i], NULL, run_query, (void *) &query);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}