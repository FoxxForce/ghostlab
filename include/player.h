#ifndef PLAYER_H
#define PLAYER_H

#include <arpa/inet.h>

typedef struct player player;
struct player
{
    char id[9];
    char port[5];
    char x[4];
    char y[4];
    char score[5];
    char ip[16];
    int ready;
};

player * create_player(char id[9],char port [5]);

#endif // PLAYER
