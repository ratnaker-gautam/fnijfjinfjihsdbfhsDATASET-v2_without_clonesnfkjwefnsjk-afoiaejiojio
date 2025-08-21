//Falcon-180B DATASET v1.0 Category: Database querying ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <mysql/mysql.h>

#define MAX_CLIENTS 10
#define MAX_QUERY_LEN 1000

typedef struct client_data {
    char query[MAX_QUERY_LEN];
    MYSQL_RES *result;
    MYSQL_ROW row;
    int finished;
} client_data;

void *handle_client(void *arg) {
    client_data *data = (client_data *) arg;

    if (mysql_query(&data->result, data->query)) {
        fprintf(stderr, "Error executing query: %s\n", mysql_error(&data->result));
        exit(1);
    }

    data->finished = 1;
}

int main() {
    MYSQL *conn;
    pthread_t threads[MAX_CLIENTS];
    client_data clients[MAX_CLIENTS];

    if (!(conn = mysql_init(NULL))) {
        fprintf(stderr, "Failed to initialize MySQL\n");
        exit(1);
    }

    if (!mysql_real_connect(conn, "localhost", "username", "password", "database_name", 0, NULL, 0)) {
        fprintf(stderr, "Error connecting to database: %s\n", mysql_error(conn));
        exit(1);
    }

    int num_clients = 0;

    while (num_clients < MAX_CLIENTS && fgets(clients[num_clients].query, MAX_QUERY_LEN, stdin)!= NULL) {
        clients[num_clients].result = mysql_store_result(conn);
        clients[num_clients].finished = 0;
        pthread_create(&threads[num_clients], NULL, handle_client, &clients[num_clients]);
        num_clients++;
    }

    for (int i = 0; i < num_clients; i++) {
        pthread_join(threads[i], NULL);
    }

    mysql_close(conn);

    return 0;
}