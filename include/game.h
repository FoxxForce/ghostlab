
#ifndef GAME_H
#define GAME_H

#include <arpa/inet.h>
#include "list_player.h"
#include "labyrinth.h"

typedef struct game game;
struct game
{
    uint8_t num;
    uint8_t nb_player;
    list_player *players;
    labyrinth *labyrinth;
    //Ajouter une liste de joueur
};
struct game * create_game(uint8_t num, uint8_t nb_player,player p );

#endif // GAME

