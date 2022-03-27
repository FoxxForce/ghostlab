
#include "../../include/send.h"

int send_list_game(int socket, struct  list_game * games){
    uint8_t nb_games = list_game_length(games);
    char message[30*nb_games];
    int position = 0;
    char line[30];
    sprintf(line, "GAMES %u***", nb_games);
    memcpy(message+position, line, strlen(line));
    position += strlen(line);
    for(int i=0; i<nb_games; i++){
        games=games->next;
        sprintf(line, "OGAME %u %u***", games->g->num, games->g->nb_player );
        printf("%s\n", line);
        memcpy(message+position, line, strlen(line));
        position += strlen(line);
    }

    message[position] = '\0';
    if(send(socket, message, position, 0)==-1){
        perror("error send");
        return -1;
    }
    return 0;
}