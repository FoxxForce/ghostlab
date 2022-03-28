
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