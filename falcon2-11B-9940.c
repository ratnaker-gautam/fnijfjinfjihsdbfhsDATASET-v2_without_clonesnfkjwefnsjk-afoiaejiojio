//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql/mysql.h>

#define MAX_NAME_LENGTH 50
#define MAX_COUNT 10

// Structure to hold employee data
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    int age;
} Employee;

// Structure to hold database connection information
typedef struct {
    MYSQL *conn;
    char *host;
    char *user;
    char *pass;
    char *db;
} DBInfo;

// Function to query the database for a specific employee
void *queryEmployee(void *arg) {
    DBInfo *db = (DBInfo *)arg;
    MYSQL_RES *res;
    MYSQL_ROW row;

    if (mysql_real_connect(db->conn, db->host, db->user, db->pass, db->db, 0, NULL, 0)!= 0) {
        fprintf(stderr, "Failed to connect to the database\n");
        exit(EXIT_FAILURE);
    }

    if (mysql_query(db->conn, "SELECT id, name, age FROM employees")!= 0) {
        fprintf(stderr, "Failed to execute query\n");
        exit(EXIT_FAILURE);
    }

    res = mysql_store_result(db->conn);

    if (res == NULL) {
        fprintf(stderr, "Failed to get results\n");
        exit(EXIT_FAILURE);
    }

    int count = 0;
    while ((row = mysql_fetch_row(res))!= NULL) {
        Employee emp;
        strncpy(emp.name, row[1], MAX_NAME_LENGTH);
        emp.id = atoi(row[0]);
        emp.age = atoi(row[2]);
        printf("ID: %d, Name: %s, Age: %d\n", emp.id, emp.name, emp.age);
        count++;
        if (count >= MAX_COUNT)
            break;
    }

    mysql_free_result(res);
    mysql_close(db->conn);

    pthread_exit(NULL);
}

// Function to initialize the database connection
void initDB(DBInfo *db) {
    db->conn = mysql_init(NULL);
    if (mysql_real_connect(db->conn, db->host, db->user, db->pass, db->db, 0, NULL, 0)!= 0) {
        fprintf(stderr, "Failed to connect to the database\n");
        exit(EXIT_FAILURE);
    }
}

// Function to handle errors and close the database connection
void closeDB(DBInfo *db) {
    mysql_close(db->conn);
}

int main() {
    DBInfo db;
    initDB(&db);

    pthread_t threads[MAX_COUNT];
    Employee employees[MAX_COUNT];

    // Initialize employees
    strcpy(employees[0].name, "John Doe");
    employees[0].age = 25;
    strcpy(employees[1].name, "Jane Smith");
    employees[1].age = 30;
    strcpy(employees[2].name, "Bob Johnson");
    employees[2].age = 35;

    // Start threads
    for (int i = 0; i < MAX_COUNT; i++) {
        pthread_create(&threads[i], NULL, queryEmployee, (void *)&db);
    }

    // Wait for threads to finish
    for (int i = 0; i < MAX_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    closeDB(&db);

    return 0;
}