//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: innovative
#include <stdio.h>

typedef struct data
{
    int id;
    char name[50];
    int score;
} data;

typedef struct database
{
    data data[10];
    int size;
} database;

void add_data(database *db, int id, char *name, int score)
{
    data new_data;
    new_data.id = id;
    strcpy(new_data.name, name);
    new_data.score = score;
    
    if (db->size == 10)
    {
        printf("Database is full\n");
    }
    else
    {
        db->data[db->size] = new_data;
        db->size++;
    }
}

void search_data(database *db, int id)
{
    int i;
    for (i = 0; i < db->size; i++)
    {
        if (db->data[i].id == id)
        {
            printf("ID: %d, Name: %s, Score: %d\n", db->data[i].id, db->data[i].name, db->data[i].score);
            break;
        }
    }
}

int main()
{
    database db;
    db.size = 10;

    add_data(&db, 1, "John", 90);
    add_data(&db, 2, "Jane", 85);
    add_data(&db, 3, "Alex", 95);

    search_data(&db, 2);

    return 0;
}