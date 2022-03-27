
#ifndef GAME_H
#define GAME_H

#include <arpa/inet.h>
#include "list_player.h"

typedef struct labyrinth labyrinth;
struct labyrinth
{
    uint16_t h;
    uint16_t w;
    char **laby;
    //Ajouter une liste de joueur
};

#endif // GAME

