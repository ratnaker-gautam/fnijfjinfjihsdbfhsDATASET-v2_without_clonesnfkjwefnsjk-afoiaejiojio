//Falcon2-11B DATASET v1.0 Category: Movie Rating System ; Style: innovative
#include<stdio.h>
#include<stdlib.h>

struct movie{
    char title[50];
    int rating;
};

struct movie movies[10];
int num_movies = 0;

int main(){
    int choice;
    
    printf("Welcome to the Movie Rating System!\n");
    
    do{
        printf("1. Add a movie\n");
        printf("2. Display all movies\n");
        printf("3. Search for a movie by title\n");
        printf("4. Update the rating of a movie\n");
        printf("5. Delete a movie\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d",&choice);
        
        switch(choice){
            case 1:
                add_movie();
                break;
            case 2:
                display_movies();
                break;
            case 3:
                search_movie();
                break;
            case 4:
                update_rating();
                break;
            case 5:
                delete_movie();
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }while(choice!= 6);
    
    return 0;
}

void add_movie(){
    int choice;
    
    printf("Enter the title of the movie: ");
    scanf("%s",movies[num_movies].title);
    
    printf("Enter the rating of the movie: ");
    scanf("%d",&movies[num_movies].rating);
    
    printf("New movie added successfully!\n");
    
    num_movies++;
}

void display_movies(){
    int i;
    
    printf("Movie ID\tTitle\tRating\n");
    
    for(i=0; i<num_movies; i++){
        printf("%d\t%s\t%d\n",i+1,movies[i].title,movies[i].rating);
    }
}

void search_movie(){
    int choice;
    char title[50];
    
    printf("Enter the title of the movie you want to search for: ");
    scanf("%s",title);
    
    for(int i=0; i<num_movies; i++){
        if(strcmp(movies[i].title,title) == 0){
            printf("Movie found! ID: %d\n",i+1);
        }
    }
}

void update_rating(){
    int choice;
    int new_rating;
    char title[50];
    
    printf("Enter the ID of the movie you want to update: ");
    scanf("%d",&choice);
    
    printf("Enter the new rating for the movie: ");
    scanf("%d",&new_rating);
    
    printf("Enter the title of the movie you want to update: ");
    scanf("%s",title);
    
    for(int i=0; i<num_movies; i++){
        if(choice == i+1 && strcmp(title,movies[i].title) == 0){
            movies[i].rating = new_rating;
            printf("Rating updated successfully!\n");
            break;
        }
    }
}

void delete_movie(){
    int choice;
    char title[50];
    
    printf("Enter the ID of the movie you want to delete: ");
    scanf("%d",&choice);
    
    printf("Enter the title of the movie you want to delete: ");
    scanf("%s",title);
    
    for(int i=0; i<num_movies; i++){
        if(choice == i+1 && strcmp(title,movies[i].title) == 0){
            printf("Movie deleted successfully!\n");
            break;
        }
    }
}