//Falcon-180B DATASET v1.0 Category: Database querying ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <mysql/mysql.h>

#define MAX_QUERIES 10
#define MAX_DATA_SIZE 100

struct query_data {
    char query[MAX_DATA_SIZE];
    int result_count;
};

void *run_query(void *data) {
    struct query_data *query_data = (struct query_data *) data;
    MYSQL *conn = mysql_init(NULL);
    MYSQL_RES *result = NULL;
    MYSQL_ROW row;
    int count = 0;

    if (!mysql_real_connect(conn, "localhost", "username", "password", "database_name", 0, NULL, 0)) {
        printf("Error connecting to database: %s\n", mysql_error(conn));
        exit(1);
    }

    if (mysql_query(conn, query_data->query)) {
        printf("Error running query: %s\n", mysql_error(conn));
        exit(1);
    }

    result = mysql_store_result(conn);

    while ((row = mysql_fetch_row(result))!= NULL) {
        count++;
    }

    query_data->result_count = count;

    mysql_close(conn);
}

int main() {
    pthread_t threads[MAX_QUERIES];
    struct query_data query_data[MAX_QUERIES];
    int i;

    for (i = 0; i < MAX_QUERIES; i++) {
        sprintf(query_data[i].query, "SELECT COUNT(*) FROM table_name WHERE column_name = '%d'", i);
        pthread_create(&threads[i], NULL, run_query, &query_data[i]);
    }

    for (i = 0; i < MAX_QUERIES; i++) {
        pthread_join(threads[i], NULL);
        printf("Result count for query %d: %d\n", i, query_data[i].result_count);
    }

    return 0;
}