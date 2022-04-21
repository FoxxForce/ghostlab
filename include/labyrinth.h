
#ifndef LABYRINTH_H
#define LABYRINTH_H

#include <arpa/inet.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include "player.h"


typedef struct labyrinth labyrinth;
struct labyrinth
{
    uint16_t h;
    uint16_t w;
    uint8_t nb_ghosts;
    char **laby;
    //Ajouter une liste de joueur
};
static const char GHOST = '2';
static const char WALL = '1';

labyrinth * create_labyrinth(uint16_t h, u_int16_t w, uint8_t f);
void put_ghost(labyrinth * labyrinth, int nb_ghosts);
void print_labyrinth(labyrinth * labyrinth);
int up_move(labyrinth * labyrinth, player * p, char *d);
int down_move(labyrinth * labyrinth, player * p, char *d);
int left_move(labyrinth * labyrinth, player * p, char *d);
int right_move(labyrinth * labyrinth, player * p, char *d);
void free_labyrinth(labyrinth * labyrinth);
int position_player(labyrinth * labyrinth, player * p);
#endif // LABYRINTH

