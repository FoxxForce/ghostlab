#ifndef PLAYER_H
#define PLAYER_H

#include <arpa/inet.h>
#include <time.h>

typedef struct player player;
struct player
{
    char id[9];
    char port[5];
    char x[4];
    char y[4];
    char score[5];
    char ip[16];
    int items[3]; //item[0] : Bonus | items[1] : Téléporteur | items[2] : Piège
    int cheat;
    int godmode;
    int ready;
    int bonus;
};

player * create_player(char id[9],char port [5]);
int give_item(player * p);
#endif // PLAYER
