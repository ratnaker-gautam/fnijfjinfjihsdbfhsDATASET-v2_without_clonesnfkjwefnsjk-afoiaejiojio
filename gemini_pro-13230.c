//GEMINI-pro DATASET v1.0 Category: Database querying ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <sqlite3.h>

// Define the maximum length of a query string.
#define QUERY_MAX_LEN 1024

// Define the maximum number of results to return.
#define RESULT_MAX_COUNT 100

// Define the structure of a result row.
typedef struct
{
    int id;
    char *name;
    int age;
} result_row;

// Define the structure of a database connection.
typedef struct
{
    sqlite3 *db;
    sqlite3_stmt *stmt;
} database_connection;

// Open a database connection.
database_connection *database_open(const char *filename)
{
    database_connection *db = malloc(sizeof(database_connection));
    if (db == NULL)
    {
        return NULL;
    }

    int rc = sqlite3_open(filename, &db->db);
    if (rc != SQLITE_OK)
    {
        free(db);
        return NULL;
    }

    return db;
}

// Close a database connection.
void database_close(database_connection *db)
{
    sqlite3_finalize(db->stmt);
    sqlite3_close(db->db);
    free(db);
}

// Prepare a query statement.
int database_prepare_query(database_connection *db, const char *query)
{
    int rc = sqlite3_prepare_v2(db->db, query, -1, &db->stmt, NULL);
    if (rc != SQLITE_OK)
    {
        return rc;
    }

    return 0;
}

// Execute a query statement.
int database_execute_query(database_connection *db)
{
    int rc = sqlite3_step(db->stmt);
    if (rc != SQLITE_ROW && rc != SQLITE_DONE)
    {
        return rc;
    }

    return 0;
}

// Get the next result row.
result_row *database_get_next_row(database_connection *db)
{
    result_row *row = malloc(sizeof(result_row));
    if (row == NULL)
    {
        return NULL;
    }

    row->id = sqlite3_column_int(db->stmt, 0);
    row->name = (char *)sqlite3_column_text(db->stmt, 1);
    row->age = sqlite3_column_int(db->stmt, 2);

    return row;
}

// Free a result row.
void database_free_row(result_row *row)
{
    free(row->name);
    free(row);
}

// Print the results of a query.
void database_print_results(database_connection *db)
{
    int count = 0;

    while (database_execute_query(db) == SQLITE_ROW)
    {
        result_row *row = database_get_next_row(db);
        if (row == NULL)
        {
            break;
        }

        printf("%d %s %d\n", row->id, row->name, row->age);
        database_free_row(row);

        count++;
        if (count >= RESULT_MAX_COUNT)
        {
            break;
        }
    }
}

// Main function.
int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <database file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    database_connection *db = database_open(argv[1]);
    if (db == NULL)
    {
        fprintf(stderr, "Error: Could not open database file '%s'.\n", argv[1]);
        return EXIT_FAILURE;
    }

    char query[QUERY_MAX_LEN];
    snprintf(query, QUERY_MAX_LEN, "SELECT * FROM people");

    if (database_prepare_query(db, query) != SQLITE_OK)
    {
        fprintf(stderr, "Error: Could not prepare query '%s'.\n", query);
        database_close(db);
        return EXIT_FAILURE;
    }

    database_print_results(db);

    database_close(db);

    return EXIT_SUCCESS;
}