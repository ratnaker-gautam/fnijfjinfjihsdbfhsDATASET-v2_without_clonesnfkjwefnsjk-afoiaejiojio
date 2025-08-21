//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 4
#define NUM_QUERIES 100000

sem_t semaphore;
sqlite3 *db;

typedef struct {
  int id;
  char *query;
  sqlite3_stmt *stmt;
  pthread_t thread;
  int num_results;
} query_t;

void *query_thread(void *arg) {
  query_t *q = (query_t *)arg;

  sem_wait(&semaphore);
  int rc = sqlite3_prepare_v2(db, q->query, -1, &q->stmt, NULL);
  sem_post(&semaphore);

  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error preparing statement: %s\n", sqlite3_errmsg(db));
    return NULL;
  }

  while ((rc = sqlite3_step(q->stmt)) == SQLITE_ROW) {
    q->num_results++;
  }

  if (rc != SQLITE_DONE) {
    fprintf(stderr, "Error executing statement: %s\n", sqlite3_errmsg(db));
    return NULL;
  }

  sqlite3_finalize(q->stmt);

  return NULL;
}

int main(int argc, char **argv) {
  int rc;

  rc = sqlite3_open("test.db", &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "Error opening database: %s\n", sqlite3_errmsg(db));
    return EXIT_FAILURE;
  }

  sem_init(&semaphore, 0, 1);

  query_t queries[NUM_QUERIES];
  for (int i = 0; i < NUM_QUERIES; i++) {
    queries[i].id = i;
    queries[i].query = "SELECT * FROM test WHERE id = ?";
    queries[i].stmt = NULL;
    queries[i].num_results = 0;

    pthread_create(&queries[i].thread, NULL, query_thread, &queries[i]);
  }

  for (int i = 0; i < NUM_QUERIES; i++) {
    pthread_join(queries[i].thread, NULL);
  }

  for (int i = 0; i < NUM_QUERIES; i++) {
    printf("Query %d: %d results\n", queries[i].id, queries[i].num_results);
  }

  sqlite3_close(db);
  sem_destroy(&semaphore);

  return EXIT_SUCCESS;
}