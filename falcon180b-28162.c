//Falcon-180B DATASET v1.0 Category: Database querying ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <mysql/mysql.h>

#define MAX_THREADS 10
#define MAX_ROWS 1000

struct thread_data {
    int thread_id;
    char query[MAX_ROWS];
};

void *thread_function(void *arg) {
    struct thread_data *data = arg;
    int thread_id = data->thread_id;
    char query[MAX_ROWS] = {0};

    sprintf(query, "SELECT * FROM my_table WHERE id = %d", thread_id);

    MYSQL *conn = mysql_init(NULL);
    if (!mysql_real_connect(conn, "localhost", "username", "password", "database_name", 0, NULL, 0)) {
        printf("Error connecting to database: %s\n", mysql_error(conn));
        exit(1);
    }

    MYSQL_RES *result = mysql_query(conn, query);
    if (!result) {
        printf("Error executing query: %s\n", mysql_error(conn));
        exit(1);
    }

    printf("Thread %d executed query: %s\n", thread_id, query);
    printf("Thread %d got %d rows\n", thread_id, mysql_num_rows(result));

    mysql_close(conn);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    struct thread_data data[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].thread_id = i;
        sprintf(data[i].query, "SELECT * FROM my_table WHERE id = %d", i);
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}