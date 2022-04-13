#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../include/game.h"

game create_game(uint8_t num, uint8_t nb_player,player p ){

    game g;
    g.num = num;
    g.nb_player = nb_player;
    g.players = create();
    if(insertion(g.players,p) == -1){
        exit(EXIT_FAILURE);
    }
    //Pour le moment j'ai mis hauteur et largeur à 10 après on pourra changer
    g.labyrinth = create_labyrinth(10,10);
    return g;

}
