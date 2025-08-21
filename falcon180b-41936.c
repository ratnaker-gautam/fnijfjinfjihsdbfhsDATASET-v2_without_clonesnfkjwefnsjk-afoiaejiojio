//Falcon-180B DATASET v1.0 Category: Database querying ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql/mysql.h>

#define MAX_QUERY_LENGTH 1000
#define MAX_RESULT_LENGTH 1000

// Function prototypes
void execute_query(MYSQL *conn, char *query);
void print_result(MYSQL_RES *result);

int main() {
    MYSQL *conn;
    char server[] = "localhost";
    char user[] = "username";
    char password[] = "password";
    char database[] = "database_name";

    conn = mysql_init(NULL);

    if (!mysql_real_connect(conn, server, user, password, database, 0, NULL, 0)) {
        fprintf(stderr, "Failed to connect to MySQL: %s\n", mysql_error(conn));
        exit(1);
    }

    printf("Connected to MySQL server.\n");

    // Example queries
    char query1[MAX_QUERY_LENGTH] = "SELECT * FROM users WHERE age > 18";
    char query2[MAX_QUERY_LENGTH] = "INSERT INTO users (name, age) VALUES ('John', 25)";
    char query3[MAX_QUERY_LENGTH] = "UPDATE users SET age = 30 WHERE id = 1";
    char query4[MAX_QUERY_LENGTH] = "DELETE FROM users WHERE id = 1";

    execute_query(conn, query1);
    execute_query(conn, query2);
    execute_query(conn, query3);
    execute_query(conn, query4);

    mysql_close(conn);

    return 0;
}

void execute_query(MYSQL *conn, char *query) {
    if (mysql_query(conn, query)) {
        fprintf(stderr, "Failed to execute query: %s\n", mysql_error(conn));
        exit(1);
    }
}

void print_result(MYSQL_RES *result) {
    MYSQL_ROW row;
    int num_rows = mysql_num_rows(result);

    printf("Query result:\n");
    while ((row = mysql_fetch_row(result))!= NULL) {
        for (int i = 0; i < mysql_num_fields(result); i++) {
            printf("%s ", row[i]? row[i] : "NULL");
        }
        printf("\n");
    }

    if (num_rows == 0) {
        printf("No rows found.\n");
    }

    mysql_free_result(result);
}