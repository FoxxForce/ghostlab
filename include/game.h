
#ifndef GAME_H
#define GAME_H

#include <arpa/inet.h>
#include "player.h"

typedef struct game game;
struct game
{
    uint8_t num;
    uint8_t nb_player;
    char **labyrinth;
    //Ajouter une liste de joueur
};

#endif // GAME

