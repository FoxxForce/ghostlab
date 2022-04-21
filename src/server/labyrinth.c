#include "../../include/labyrinth.h"

labyrinth * create_labyrinth(uint16_t h, u_int16_t w, uint8_t f){
    struct labyrinth * labyrinth = malloc(sizeof(* labyrinth));
    if(labyrinth==NULL){
        return NULL;
    } 
    labyrinth->h = h;
    labyrinth->w = w;
    labyrinth->nb_ghosts = 0;
    labyrinth->laby = malloc(sizeof(char *)*h);
    if(labyrinth->laby==NULL){
        return NULL;
    } 
    for(int i=0; i<h; i++){
        labyrinth->laby[i] =malloc(sizeof(char)*w);
        if(labyrinth->laby[i]==NULL){
        return NULL;
    } 
        for(int j=0; j<w; j++){
            labyrinth->laby[i][j] = '0';
        }
    }
    put_ghost(labyrinth, f);
    return labyrinth;
}

void put_ghost(labyrinth * labyrinth, int nb_ghosts){
    labyrinth->laby[0][0] = GHOST;
    srand(time(NULL));
    int x;
    int y;
    for(int i=0; i<nb_ghosts; i++){
        do{
            x = rand() % labyrinth->h;
            y = rand() % labyrinth->w;
        }
        while(labyrinth->laby[x][y]!='0');
        labyrinth->laby[x][y] = GHOST;
    }
    labyrinth->nb_ghosts += nb_ghosts;
}

void print_labyrinth(labyrinth * labyrinth){
    for(int i=0; i<labyrinth->h; i++){
        for(int j=0; j<labyrinth->w; j++){
            printf("%c", labyrinth->laby[i][j]);
        }
        printf("\n");
    }
}
int position_player(labyrinth * labyrinth, player * p){
    int x;
    int y;
    do{
        x = rand() % labyrinth->h;
        y = rand() % labyrinth->w;
    }
    while(labyrinth->laby[x][y]!='0');
    sprintf(p->x, "%03d", x);
    sprintf(p->y, "%03d", y);
}

int up_move(labyrinth * labyrinth, player * p, char *d){
    int distance = atoi(d);
    int x = atoi(p->x);
    int y = atoi(p->y);
    int score = atoi(p->score);
    int b = 0;
    int i;
    for(i=1; i<distance+1; i++){
        if(x-i<0 || labyrinth->laby[x-i][y]==WALL){
            break;
        }
        if(labyrinth->laby[x-i][y]==GHOST){
            b = 1;
            score += 50;
            labyrinth->laby[x+i][y] = '0';
        }
    }
    sprintf(p->x, "%03d", x-i+1);
    sprintf(p->score, "%04d", score);
    return b;
}

int down_move(labyrinth * labyrinth, player * p, char *d){
    int distance = atoi(d);
    int x = atoi(p->x);
    int y = atoi(p->y);
    int score = atoi(p->score);
    int b = 0;
    int i;
    for(i=1; i<distance+1; i++){
        if(x+i>labyrinth->h || labyrinth->laby[x+i][y]==WALL){
            break;
        }
        if(labyrinth->laby[x+i][y]==GHOST){
            b = 1;
            score += 50;
            labyrinth->laby[x+i][y] = '0';
        }
    }
    sprintf(p->x, "%03d", x+i-1);
    sprintf(p->score, "%04d", score);
    return b;
}

int left_move(labyrinth * labyrinth, player * p, char *d){
    int distance = atoi(d);
    int x = atoi(p->x);
    int y = atoi(p->y);
    int score = atoi(p->score);
    int b = 0;
    int i;
    for(i=1; i<distance+1; i++){
        if(y<0 || labyrinth->laby[x][y-i]==WALL){
            break;
        }
        if(labyrinth->laby[x][y-i]==GHOST){
            b = 1;
            score += 50;
            labyrinth->laby[x][y-i] = '0';
        }
    }
    sprintf(p->y, "%03d", y-i+1);
    sprintf(p->score, "%04d", score);
    return b;
}

int right_move(labyrinth * labyrinth, player * p, char *d){
    int distance = atoi(d);
    int x = atoi(p->x);
    int y = atoi(p->y);
    int score = atoi(p->score);
    int b = 0;
    int i;
    for(i=1; i<distance+1; i++){
        if(y+i>labyrinth->w || labyrinth->laby[x][y+i]==WALL){
            break;
        }
        if(labyrinth->laby[x][y+i]==GHOST){
            b = 1;
            score += 50;
            labyrinth->laby[x][y+i] = '0';
        }
    }
    sprintf(p->y, "%03d", y+i-1);
    sprintf(p->score, "%04d", score);
    return b;
}

void free_labyrinth(labyrinth * labyrinth){
    for(int i=0; i<labyrinth->h; i++){
        free(labyrinth->laby[i]);
    }
    free(labyrinth);
}