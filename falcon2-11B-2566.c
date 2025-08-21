//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <mysql/mysql.h>

#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 50
#define MAX_YEAR_LENGTH 4

void add_book(char title[MAX_TITLE_LENGTH], char author[MAX_AUTHOR_LENGTH], int year) {
    MYSQL *conn;
    char query[256];

    sprintf(query, "INSERT INTO books (title, author, year) VALUES ('%s', '%s', %d)", title, author, year);

    if ((conn = mysql_real_connect(NULL, "localhost", "username", "password", "database", 0, NULL, 0)) == NULL) {
        fprintf(stderr, "Error connecting to database.\n");
        exit(1);
    }

    if (mysql_query(conn, query)) {
        fprintf(stderr, "Error adding book to database.\n");
        mysql_close(conn);
        exit(1);
    }

    printf("Book added successfully.\n");
    mysql_close(conn);
}

void update_book(char title[MAX_TITLE_LENGTH], char author[MAX_AUTHOR_LENGTH], int year) {
    MYSQL *conn;
    char query[256];

    sprintf(query, "UPDATE books SET title = '%s', author = '%s', year = %d WHERE title = '%s'",
            title, author, year, title);

    if ((conn = mysql_real_connect(NULL, "localhost", "username", "password", "database", 0, NULL, 0)) == NULL) {
        fprintf(stderr, "Error connecting to database.\n");
        exit(1);
    }

    if (mysql_query(conn, query)) {
        fprintf(stderr, "Error updating book in database.\n");
        mysql_close(conn);
        exit(1);
    }

    printf("Book updated successfully.\n");
    mysql_close(conn);
}

void delete_book(char title[MAX_TITLE_LENGTH]) {
    MYSQL *conn;
    char query[256];

    sprintf(query, "DELETE FROM books WHERE title = '%s'", title);

    if ((conn = mysql_real_connect(NULL, "localhost", "username", "password", "database", 0, NULL, 0)) == NULL) {
        fprintf(stderr, "Error connecting to database.\n");
        exit(1);
    }

    if (mysql_query(conn, query)) {
        fprintf(stderr, "Error deleting book from database.\n");
        mysql_close(conn);
        exit(1);
    }

    printf("Book deleted successfully.\n");
    mysql_close(conn);
}

int main() {
    MYSQL *conn;

    if ((conn = mysql_real_connect(NULL, "localhost", "username", "password", "database", 0, NULL, 0)) == NULL) {
        fprintf(stderr, "Error connecting to database.\n");
        exit(1);
    }

    add_book("The Great Gatsby", "F. Scott Fitzgerald", 1925);
    add_book("To Kill a Mockingbird", "Harper Lee", 1960);
    add_book("Pride and Prejudice", "Jane Austen", 1813);

    update_book("The Great Gatsby", "F. Scott Fitzgerald", 1926);
    update_book("To Kill a Mockingbird", "Harper Lee", 1961);

    delete_book("Pride and Prejudice");

    mysql_close(conn);
    return 0;
}