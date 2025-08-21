//Falcon-180B DATASET v1.0 Category: Database querying ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <mysql/mysql.h>

#define MAX_QUERIES 10
#define MAX_THREADS 5
#define DATABASE "testdb"
#define USER "testuser"
#define PASSWORD "testpassword"
#define HOST "localhost"

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

struct query {
    char *sql;
    int id;
};

void *run_query(void *arg) {
    struct query *query = (struct query *) arg;
    MYSQL *conn = mysql_init(NULL);
    if (!mysql_real_connect(conn, HOST, USER, PASSWORD, DATABASE, 0, NULL, 0)) {
        fprintf(stderr, "Error connecting to database: %s\n", mysql_error(conn));
        exit(1);
    }
    if (mysql_query(conn, query->sql)) {
        fprintf(stderr, "Error executing query: %s\n", mysql_error(conn));
        exit(1);
    }
    printf("Query %d executed successfully\n", query->id);
    mysql_close(conn);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_THREADS];
    struct query queries[MAX_QUERIES];
    int i, j, rc;

    for (i = 0; i < MAX_QUERIES; i++) {
        queries[i].id = i + 1;
        queries[i].sql = (char *) malloc(100);
        sprintf(queries[i].sql, "INSERT INTO testtable (id, name) VALUES (%d, 'Name %d')", i + 1, i + 1);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        for (j = 0; j < MAX_QUERIES; j++) {
            rc = pthread_create(&threads[i], NULL, run_query, &queries[j]);
            if (rc) {
                fprintf(stderr, "Error creating thread: %s\n", strerror(rc));
                exit(1);
            }
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}