
#include "../../include/send.h"

int send_list_game(int socket, struct  list_game * games){
    uint8_t nb_games = list_game_length(games);
    char message[30*nb_games];
    int position = 0;
    memcpy(message+position,"GAMES ", sizeof(char)*6);
    position += sizeof(char)*6;
    memcpy(message+position, &nb_games, sizeof(uint8_t));
    position += sizeof(uint8_t);
    memcpy(message+position, "***", sizeof(char)*3);
    position += sizeof(char)*3;
    for(int i=0; i<nb_games; i++){
        games=games->next;
        memcpy(message+position,"OGAME ", sizeof(char)*6);
        position += sizeof(char)*6;
        memcpy(message+position, &games->g->num, sizeof(uint8_t));
        position += sizeof(uint8_t);
        memcpy(message+position, " ", sizeof(char));
        position += sizeof(char);
        memcpy(message+position, &games->g->nb_player, sizeof(uint8_t));
        position += sizeof(uint8_t);
        memcpy(message+position, "***", sizeof(char)*3);
        position += sizeof(char)*3;
        
    }

    message[position] = '\0';
    if(send(socket, message, position, 0)==-1){
        perror("error send");
        return -1;
    }
    return 0;
}

int send_list_player(int socket, struct game * game, uint8_t m){
    if(game==NULL){
        if(send(socket, "DUNNO***", 8, 0)==-1){
            perror("error send");
            return -1;
        }
        return 0;
    }
    char message[20*(game->nb_player+1)];
    int position = 0;
    memcpy(message+position,"LIST! ", sizeof(char)*6);
    position += sizeof(char)*6;
    memcpy(message+position, &m, sizeof(uint8_t));
    position += sizeof(uint8_t);
    memcpy(message+position," ", sizeof(char));
    position += sizeof(char);
    memcpy(message+position, &game->nb_player, sizeof(uint8_t));
    position += sizeof(uint8_t);
    memcpy(message+position, "***", sizeof(char)*3);
    position += sizeof(char)*3;
    list_player * players = game->players->next;
    for(int i=0; i<game->nb_player; i++){
        memcpy(message+position,"PLAYR ", sizeof(char)*6);
        position += sizeof(char)*6;
        memcpy(message+position, players->p.id, sizeof(char)*8);
        position += sizeof(char)*8;
        memcpy(message+position, "***", sizeof(char)*3);
        position += sizeof(char)*3;
        players = players->next;
    }
    message[position] = '\0';
    if(send(socket, message, position, 0)==-1){
        perror("error send");
        return -1;
    }
    return 0;
}