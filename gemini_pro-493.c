//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Ken Thompson
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# define lane_width 6

typedef struct lane{
    int id;
    int len;
    char** ptr;
    struct lane* next;
}   lane;

lane* lanes = NULL;

unsigned int add_lane(int id){
    lane* l = malloc(sizeof(lane));
    l->id = id;
    l->len = 0;
    l->next = lanes;
    l->ptr = NULL;
    lanes = l;
    return id;
}

int find_best_lane(){
    static int count = 0;
    count = (count+1)%4;
    return count;
}

void car_creates(char* name){
    static int car_id = 0;
    static int count = 0;
    car_id++;
    count = (count+1)%4;
    lane* l = lanes;
    while(l){
        if(l->id == find_best_lane()){
            l->len++;
            l->ptr = realloc(l->ptr, l->len*sizeof(char*));
            l->ptr[l->len-1] = name;
            return;
        }
        l = l->next;
    }
    add_lane(count);
    l = lanes;
    while(l->next)    l = l->next;
    l->len++;
    l->ptr = realloc(l->ptr, l->len*sizeof(char*));
    l->ptr[l->len-1] = name;
}

void car_eliminate(char* name){
    lane* l = lanes;
    while(l){
        int i;
        for(i=0;i<l->len;++i){
            if(!strcmp(name, l->ptr[i])){
                while(i<l->len-1)
                    l->ptr[i] = l->ptr[i+1];
                l->len--;
                l->ptr = realloc(l->ptr, l->len*sizeof(char*));
                return;
            }
        }
        l = l->next;
    }
}

int main(int argc, char* argv[]){
    char buf[1024];
    while(fgets(buf, 1024, stdin) != NULL){
        if(strlen(buf)>1){
            char* start = buf;
            char* end = buf;
            while(*end != '\n' && *end != '\0')    end++;
            *end = '\0';
            end = start;
            while(*end)    end++;
            while(end > start && *end != ' ')    end--;
            *end = '\0';
            if(*start == '+')
                car_creates(start+1);
            if(*start == '-')
                car_eliminate(start+1);
        }
    }
    return 0;
}