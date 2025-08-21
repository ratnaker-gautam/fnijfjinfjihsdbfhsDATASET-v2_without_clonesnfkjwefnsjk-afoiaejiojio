//Falcon-180B DATASET v1.0 Category: Database querying ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <mysql/mysql.h>

#define MAX_THREADS 5
#define MAX_ROWS 100
#define MAX_COLUMNS 5
#define QUERY "SELECT * FROM my_table"

typedef struct {
    char *query;
    int num_rows;
    int num_columns;
} query_info_t;

void *thread_func(void *arg) {
    query_info_t *info = (query_info_t *) arg;
    MYSQL *conn = mysql_init(NULL);
    MYSQL_RES *result = NULL;
    MYSQL_ROW row;
    int i, j;

    if (!mysql_real_connect(conn, "localhost", "username", "password", "database", 0, NULL, 0)) {
        printf("Error: Unable to connect to MySQL: %s\n", mysql_error(conn));
        exit(1);
    }

    if (mysql_query(conn, info->query)) {
        printf("Error: Unable to execute query: %s\n", mysql_error(conn));
        exit(1);
    }

    result = mysql_store_result(conn);
    if (result == NULL) {
        printf("Error: Unable to retrieve result\n");
        exit(1);
    }

    for (i = 0; i < info->num_rows; i++) {
        row = mysql_fetch_row(result);
        for (j = 0; j < info->num_columns; j++) {
            printf("%s ", row[j]? row[j] : "NULL");
        }
        printf("\n");
    }

    mysql_free_result(result);
    mysql_close(conn);

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    query_info_t info[MAX_THREADS];
    int i;

    for (i = 0; i < MAX_THREADS; i++) {
        info[i].query = QUERY;
        info[i].num_rows = MAX_ROWS;
        info[i].num_columns = MAX_COLUMNS;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &info[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}