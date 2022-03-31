#include "../../include/server.h"

uint8_t nb_games = 2;
struct list_game * games_no_start;
struct list_game * games_start;

void * connexion(void *info){
    char message[1024];
    message[0] ='a';
    message[1]='\n';
    int socket_client;
    memcpy(&socket_client, info, sizeof(int));
    free(info);
    
    if(send_list_game(socket_client, games_no_start)==-1){
        return NULL;
    }

    while(strcmp(message, "START***")){
        int recu = recv(socket_client, message, 50, 0);
        if(recu<=0){
            perror("error recv");
            return NULL;
        }
        message[recu] = '\0';
        if(VERB){
            printf("%s\n", message);
        }
        if(strncmp(message, "NEWPL", 5)==0){

        }
        else if(strncmp(message, "REGIS", 5)==0){
            
        }
        else if(strncmp(message, "GAME?", 5)==0){
            send_list_game(socket_client, games_no_start);
        }
        else if(strncmp(message, "LIST?", 5)==0){
            uint8_t m = 0;
            memcpy(&m,message+6, sizeof(char));
            game * g = get_game(games_no_start, m);
            send_list_player(socket_client, g, m);
        }else if(strcmp(message, "START***")==0){

        }
        else{
            printf("Message reçu non conforme : %s\n", message);
            close(socket_client);
            return NULL;
        }
    }
    printf("Start!\n");
    while(1){  
    }
    return NULL;
}



int main(int argc, char * argv[]) {
    games_no_start = create_list_game();
    games_start = create_list_game();
    list_player* joueurs= create();
    for(int i=0; i<10; i++){
        struct player p;
        char op[9];
        sprintf(op, "Joueur0%d", i);
        strncpy(p.id,op,8);
        p.id[8]='\0';
        strncpy(p.port,"7896",4);
        p.port[4]='\0';
        insertion(joueurs,p);
    }
    struct game *g1 = malloc(sizeof(struct game *));
    g1->nb_player =10;
    g1->num = 1;
    g1->labyrinth = NULL;
    g1->players = joueurs;

    joueurs= create();
    for(int i=0; i<10; i++){
        struct player p;
        char op[9];
        sprintf(op, "Joueur-%d", i);
        strncpy(p.id,op,8);
        p.id[8]='\0';
        strncpy(p.port,"7896",4);
        p.port[4]='\0';
        insertion(joueurs,p);
    }
    struct game *g2 = malloc(sizeof(struct game *));
    g2->nb_player =10;
    g2->num = 8;
    g2->labyrinth = NULL;
    g2->players = joueurs;
    
    joueurs= create();
    struct game *g3 = malloc(sizeof(struct game *));
    g3->nb_player = 0;
    g3->num = 3;
    g3->labyrinth = NULL;
    g3->players = joueurs;

    list_game_insertion(games_no_start,g1);
    list_game_insertion(games_no_start,g2);
    list_game_insertion(games_no_start,g3);
    list_game_insertion(games_no_start,g1);
    list_game_insertion(games_no_start,g2);
    list_game_insertion(games_no_start,g3);
    list_game_insertion(games_no_start,g1);
    list_game_insertion(games_no_start,g2);
    list_game_insertion(games_no_start,g3);
    list_game_insertion(games_no_start,g1);
    list_game_insertion(games_no_start,g2);
    list_game_insertion(games_no_start,g3);
    if(argc!=2){
        printf("Veuillez donner un numéro de port en argument\n");
        return -1;
    }
    int s = socket(PF_INET, SOCK_STREAM, 0);
    if(s==-1){
        perror("error socket");
        return -1;
    }
    struct sockaddr_in adresse;
    adresse.sin_family = AF_INET;
    adresse.sin_port = htons(atoi(argv[1]));
    adresse.sin_addr.s_addr=htonl(INADDR_ANY);
    if(bind(s,(struct sockaddr *)&adresse, sizeof(struct sockaddr_in))==0){
        if(listen(s, 0)==0){
            socklen_t s_len = sizeof(struct sockaddr_in);
            while(1){
                int socket_client = accept(s, (struct sockaddr *)&adresse, &s_len);
                if(socket_client==-1){
                    perror("error accept");
                    continue;
                }
                char *info = malloc(sizeof(int) + 1);
                memcpy(info, &socket_client, sizeof(int));
                info[sizeof(int)] = '\0';
                pthread_t th;
                pthread_create(&th,NULL, connexion, info);
            }
        }
        else{
            perror("error listen");
            return -1;
        }
    }
    else{
        perror("error bind");
        return -1;
    }
    return 0;
}