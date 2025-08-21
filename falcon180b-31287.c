//Falcon-180B DATASET v1.0 Category: Database querying ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql/mysql.h>

// Function prototypes
void execute_query(MYSQL *conn);

int main() {
    MYSQL *conn = NULL;

    // Connect to the database
    conn = mysql_init(NULL);
    if (!mysql_real_connect(conn, "localhost", "username", "password", "database_name", 0, NULL, 0)) {
        printf("Error connecting to database: %s\n", mysql_error(conn));
        return 1;
    }

    // Execute queries
    execute_query(conn);

    // Close the connection
    mysql_close(conn);

    return 0;
}

void execute_query(MYSQL *conn) {
    char query1[100] = "SELECT * FROM table_name WHERE column_name = 'value'";
    char query2[200] = "UPDATE table_name SET column1 = 'new_value', column2 = 'another_value' WHERE id = 1";
    char query3[300] = "INSERT INTO table_name (column1, column2, column3) VALUES ('value1', 'value2', 'value3')";

    // Execute query 1
    if (mysql_query(conn, query1)) {
        printf("Error executing query 1: %s\n", mysql_error(conn));
        return;
    }
    printf("Query 1 executed successfully\n");

    // Execute query 2
    if (mysql_query(conn, query2)) {
        printf("Error executing query 2: %s\n", mysql_error(conn));
        return;
    }
    printf("Query 2 executed successfully\n");

    // Execute query 3
    if (mysql_query(conn, query3)) {
        printf("Error executing query 3: %s\n", mysql_error(conn));
        return;
    }
    printf("Query 3 executed successfully\n");
}