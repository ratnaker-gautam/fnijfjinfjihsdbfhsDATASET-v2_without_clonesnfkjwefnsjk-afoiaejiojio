//Falcon-180B DATASET v1.0 Category: Database querying ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql/mysql.h>

// Function to connect to the MySQL database
MYSQL *connect_to_database(char *host, char *user, char *password, char *database) {
    MYSQL *conn = NULL;
    if (mysql_init(conn) == NULL) {
        fprintf(stderr, "Error initializing MySQL connection\n");
        exit(1);
    }
    if (!mysql_real_connect(conn, host, user, password, database, 0, NULL, 0)) {
        fprintf(stderr, "Error connecting to MySQL database: %s\n", mysql_error(conn));
        exit(1);
    }
    return conn;
}

// Function to execute a query and return the result set
MYSQL_RES *execute_query(MYSQL *conn, char *query) {
    if (mysql_query(conn, query)) {
        fprintf(stderr, "Error executing query: %s\n", mysql_error(conn));
        exit(1);
    }
    return mysql_store_result(conn);
}

// Function to print the result set
void print_result_set(MYSQL_RES *result) {
    int num_fields = mysql_num_fields(result);
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(result))!= NULL) {
        for (int i = 0; i < num_fields; i++) {
            printf("%s ", row[i]? row[i] : "NULL");
        }
        printf("\n");
    }
}

// Function to close the MySQL connection and result set
void close_database(MYSQL *conn, MYSQL_RES *result) {
    if (result) {
        mysql_free_result(result);
    }
    if (conn) {
        mysql_close(conn);
    }
}

// Main function to demonstrate querying the database
int main() {
    char *host = "localhost";
    char *user = "username";
    char *password = "password";
    char *database = "database_name";

    MYSQL *conn = connect_to_database(host, user, password, database);
    if (conn == NULL) {
        return 1;
    }

    char *query = "SELECT * FROM employees WHERE salary > 50000";
    MYSQL_RES *result = execute_query(conn, query);
    if (result == NULL) {
        return 1;
    }

    print_result_set(result);

    close_database(conn, result);

    return 0;
}