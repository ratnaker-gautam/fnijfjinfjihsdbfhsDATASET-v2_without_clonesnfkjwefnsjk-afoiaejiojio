//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: cheerful
#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Database;

Database create_database(char name[]) {
    Database db;
    strcpy(db.name, name);
    db.phone[0] = '\0';
    db.email[0] = '\0';
    return db;
}

void add_record(Database* db, char name[], char phone[], char email[]) {
    strcpy(db->name, name);
    strcpy(db->phone, phone);
    strcpy(db->email, email);
}

void delete_record(Database* db, char name[]) {
    if (strcmp(db->name, name) == 0) {
        strcpy(db->name, "Deleted");
        strcpy(db->phone, "---");
        strcpy(db->email, "---");
    }
}

void search_record(Database* db, char name[], char* phone, char* email) {
    if (strcmp(db->name, name) == 0) {
        strcpy(phone, db->phone);
        strcpy(email, db->email);
    }
}

void display_records(Database* db) {
    printf("Name: %s\n", db->name);
    printf("Phone: %s\n", db->phone);
    printf("Email: %s\n", db->email);
}

int main() {
    Database db = create_database("John Doe");
    add_record(&db, "Jane Doe", "1234567890", "jane@example.com");
    add_record(&db, "Jim Smith", "9876543210", "jim@example.com");
    display_records(&db);

    char name[50];
    printf("Enter the name of the record to delete: ");
    scanf("%s", name);
    delete_record(&db, name);
    display_records(&db);

    char name2[50];
    printf("Enter the name of the record to search: ");
    scanf("%s", name2);
    char phone2[20];
    char email2[50];
    search_record(&db, name2, phone2, email2);
    printf("Phone: %s\n", phone2);
    printf("Email: %s\n", email2);

    while (1) {
        char op[10];
        printf("Enter the operation (add, delete, display, search, quit): ");
        scanf("%s", op);
        if (strcmp(op, "add") == 0) {
            char name[50];
            char phone[20];
            char email[50];
            printf("Enter the name: ");
            scanf("%s", name);
            printf("Enter the phone number: ");
            scanf("%s", phone);
            printf("Enter the email: ");
            scanf("%s", email);
            add_record(&db, name, phone, email);
            display_records(&db);
        } else if (strcmp(op, "delete") == 0) {
            char name[50];
            printf("Enter the name of the record to delete: ");
            scanf("%s", name);
            delete_record(&db, name);
            display_records(&db);
        } else if (strcmp(op, "display") == 0) {
            display_records(&db);
        } else if (strcmp(op, "search") == 0) {
            char name2[50];
            printf("Enter the name of the record to search: ");
            scanf("%s", name2);
            char phone2[20];
            char email2[50];
            search_record(&db, name2, phone2, email2);
            printf("Phone: %s\n", phone2);
            printf("Email: %s\n", email2);
        } else if (strcmp(op, "quit") == 0) {
            printf("Goodbye!\n");
            return 0;
        }
    }
    return 0;
}