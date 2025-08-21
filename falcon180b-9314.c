//Falcon-180B DATASET v1.0 Category: Database querying ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sqlite3.h>

#define MAX_QUERIES 100
#define MAX_THREADS 10

typedef struct {
    int id;
    char *query;
} query_t;

query_t queries[MAX_QUERIES];

void *run_query(void *arg) {
    int i = (int) arg;
    char *errMsg = 0;
    sqlite3 *db;
    sqlite3_stmt *stmt;

    if(sqlite3_open("test.db", &db)) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return NULL;
    }

    sqlite3_prepare_v2(db, queries[i].query, -1, &stmt, NULL);

    if(sqlite3_step(stmt)!= SQLITE_DONE) {
        fprintf(stderr, "SQL error: %s\n", sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return NULL;
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];

    sqlite3 *db;
    if(sqlite3_open("test.db", &db)) {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }

    for(i=0; i<MAX_QUERIES; i++) {
        queries[i].id = i;
        sprintf(queries[i].query, "INSERT INTO test_table (id) VALUES (%d);", i);
    }

    for(i=0; i<MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, run_query, (void *)i);
    }

    for(i=0; i<MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    sqlite3_close(db);

    return 0;
}