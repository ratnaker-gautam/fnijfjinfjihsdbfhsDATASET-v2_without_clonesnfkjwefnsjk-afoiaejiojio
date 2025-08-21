//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

void sqlite_async_example(void)
{
    int rc;
    sqlite3 *db;
    char *errmsg;
    sqlite3_stmt *stmt;
    int i;

    rc = sqlite3_open(":memory:", &db);
    if(rc)
    {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    rc = sqlite3_exec(db, "CREATE TABLE t1(id INTEGER, name TEXT);", NULL, NULL, &errmsg);
    if(rc)
    {
        fprintf(stderr, "Can't create table: %s\n", errmsg);
        sqlite3_free(errmsg);
        exit(1);
    }

    rc = sqlite3_prepare_v2(db, "INSERT INTO t1 VALUES (?,?)", -1, &stmt, NULL);
    if(rc)
    {
        fprintf(stderr, "Can't prepare insert statement: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    rc = sqlite3_step(stmt);
    if(rc!= SQLITE_DONE)
    {
        fprintf(stderr, "Can't execute insert: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    rc = sqlite3_prepare_v2(db, "SELECT * FROM t1", -1, &stmt, NULL);
    if(rc)
    {
        fprintf(stderr, "Can't prepare select statement: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    rc = sqlite3_step(stmt);
    if(rc!= SQLITE_ROW)
    {
        fprintf(stderr, "Can't execute select: %s\n", sqlite3_errmsg(db));
        exit(1);
    }

    while(rc == SQLITE_ROW)
    {
        printf("id: %d, name: %s\n", sqlite3_column_int(stmt, 0), sqlite3_column_text(stmt, 1));

        rc = sqlite3_step(stmt);
    }

    rc = sqlite3_close(db);
    if(rc)
    {
        fprintf(stderr, "Can't close database: %s\n", sqlite3_errmsg(db));
        exit(1);
    }
}

int main(int argc, char **argv)
{
    sqlite_async_example();
    return 0;
}