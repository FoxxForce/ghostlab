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
        if(i%2==0){
            for(int j=0; j<w; j++){
                if(j%2==1){
                    labyrinth->laby[i][j] = WALL;
                }
                else{
                    labyrinth->laby[i][j] = 'N';
                }
            }
        }
        else{
            for(int j=0; j<w; j++){
                labyrinth->laby[i][j] = WALL;
            }
        }
    }
    int x, y;
    srand(time(NULL));
    do{
            x = rand() % labyrinth->h;
            y = rand() % labyrinth->w;
    }
    while(labyrinth->laby[x][y]!='N');
    struct cellule cell;
    cell.x = x;
    cell.y = y;
    generation(cell, labyrinth);
    put_ghost(labyrinth, f);
    return labyrinth;
}

void generation(struct cellule c, struct labyrinth * labyrinth){
    labyrinth->laby[c.x][c.y] = EMPTY;
    struct cellule neighbours[4];
    int n = rand() % 4;
    for(int i=0; i<4; i++){
        if((n+i)%4==0 && c.x>1 && labyrinth->laby[c.x-2][c.y]=='N'){
            neighbours[0].x = c.x-2;
            neighbours[0].y = c.y;
            labyrinth->laby[c.x-1][c.y] = EMPTY;
            generation(neighbours[0], labyrinth);
        }
        if((n+i)%4==1 && c.x<labyrinth->h-2 && labyrinth->laby[c.x+2][c.y]=='N'){
            neighbours[1].x = c.x+2;
            neighbours[1].y = c.y;
            labyrinth->laby[c.x+1][c.y] = EMPTY;
            generation(neighbours[1], labyrinth);
        }
        if((n+i)%4==2 && c.y>1 && labyrinth->laby[c.x][c.y-2]=='N'){
            neighbours[2].x = c.x;
            neighbours[2].y = c.y-2;
            labyrinth->laby[c.x][c.y-1] = EMPTY;
            generation(neighbours[2], labyrinth);
        }
        if((n+i)%4==3 && c.y<labyrinth->w-2 && labyrinth->laby[c.x][c.y+2]=='N'){
            neighbours[3].x = c.x;
            neighbours[3].y = c.y+2;
            labyrinth->laby[c.x][c.y+1] = EMPTY;
            generation(neighbours[3], labyrinth);
        }
    }
}
int neighbours_no_visited(struct cellule c, struct labyrinth * labyrinth, struct cellule neighbours[4]){
    int n = 0;
    if(c.x>1 && labyrinth->laby[c.x-2][c.y]=='N'){
        neighbours[n].x = c.x-2;
        neighbours[n].y = c.y;
        n++;
    }
    if(c.x<labyrinth->h-2 && labyrinth->laby[c.x+2][c.y]=='N'){
        neighbours[n].x = c.x+2;
        neighbours[n].y = c.y;
        n++;
    }
    if(c.y>1 && labyrinth->laby[c.x][c.y-2]=='N'){
        neighbours[n].x = c.x;
        neighbours[n].y = c.y-2;
        n++;
    }
    if(c.y<labyrinth->w-2 && labyrinth->laby[c.x][c.y+2]=='N'){
        neighbours[n].x = c.x;
        neighbours[n].y = c.y+2;
        n++;
    }
    return n;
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