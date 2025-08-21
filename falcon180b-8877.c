//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: dynamic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX 100

struct Movie{
    char name[MAX];
    int rating;
};

void addMovie(struct Movie* movies, int size, char* name, int rating){
    strcpy(movies[size].name, name);
    movies[size].rating = rating;
    size++;
}

void displayMovies(struct Movie* movies, int size){
    printf("\nMovies:\n");
    for(int i=0; i<size; i++){
        printf("%s - %d\n", movies[i].name, movies[i].rating);
    }
}

void searchMovie(struct Movie* movies, int size, char* name){
    int found = 0;
    for(int i=0; i<size; i++){
        if(strcmp(movies[i].name, name) == 0){
            printf("\n%s - %d\n", movies[i].name, movies[i].rating);
            found = 1;
            break;
        }
    }
    if(found == 0){
        printf("\nMovie not found!\n");
    }
}

int main(){
    struct Movie movies[MAX];
    int size = 0;

    while(1){
        printf("\n1. Add movie\n2. Display all movies\n3. Search movie\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch(choice){
            case 1:
                char name[MAX];
                int rating;
                printf("\nEnter movie name: ");
                scanf("%s", name);
                printf("Enter movie rating: ");
                scanf("%d", &rating);
                addMovie(movies, size, name, rating);
                break;

            case 2:
                displayMovies(movies, size);
                break;

            case 3:
                char search[MAX];
                printf("\nEnter movie name to search: ");
                scanf("%s", search);
                searchMovie(movies, size, search);
                break;

            case 4:
                exit(0);

            default:
                printf("\nInvalid choice!\n");
        }
    }

    return 0;
}