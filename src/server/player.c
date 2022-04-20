#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../include/player.h"


struct player * create_player(char id[9],char port [5]){
     struct player *p = malloc(sizeof(* p));
     
     strncpy(p->id,id,8);
     p->id[8]='\0';
     
     strncpy(p->port,port,4);
     p->port[4]='\0';
    
     p->ready = 0;
     return p;

}

