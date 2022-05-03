#include "../../include/server.h"

uint8_t nb_games = 10;
struct list_game * games_no_start;
struct list_game * games_start;
char port[5];
struct in_addr ip_multicast;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
//valgrind --leak-check=full --log-file="valgrind.log" ./server 2717
//valgrind --tool='helgrind'
void * connexion(void *info){
    char message[1024];
    message[0] ='a';
    message[1]='\0';
    uint8_t registered = 0;
    char  id_player[9];
    id_player[0] = 'a';
    id_player[1] = '\0';
    int socket_client;
    memcpy(&socket_client, info, sizeof(int));
    struct in_addr addr;
    memcpy(&addr, info+sizeof(int), sizeof(addr));
    free(info);
    
    if(send_list_game(socket_client, games_no_start, lock)==-1){
        return NULL;
    }

    while(strcmp(message, "START***") || registered==0){
        printf("%u %s\n", registered, id_player);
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
            if(registered!=0){
                if (send(socket_client,"REGNO***",8,0)==-1){
                    perror("error send");
                    return NULL;
                }
                continue;
            }
            else if(create_newGame(socket_client,games_no_start,message+5,nb_games, inet_ntoa(ip_multicast), port, lock)==-1){
                perror("NEWPL");
                return NULL;
            }
            ip_multicast.s_addr = htonl(ntohl(ip_multicast.s_addr) + 1);
            registered = nb_games;
            strncpy(id_player,message+6,8);
            id_player[8] = '\0';
            nb_games+=1;
        }  
        else if(strncmp(message, "REGIS", 5)==0){
            if(registered!=0){
                if (send(socket_client,"REGNO***",8,0)==-1){
                    perror("error send");
                    return NULL;
                }
                continue;
            }
            int exist = register_to_aGame(socket_client,games_no_start,message+5, lock);
            if(exist==-1){
                perror("REGIS");
                return NULL;
            }
            if(exist==1){
                registered=*(uint8_t*) &message[20];
                strncpy(id_player,message+6,8);
                id_player[8] = '\0';
                nb_games+=1;
            }
        }
        else if(strncmp(message, "GAME?", 5)==0){
            send_list_game(socket_client, games_no_start, lock);
        }
        else if(strncmp(message, "LIST?", 5)==0){
            uint8_t m = 0;
            memcpy(&m,message+6, sizeof(char));
            pthread_mutex_lock(&lock);
            game * g = get_game(games_no_start, m);
            pthread_mutex_unlock(&lock);
            send_list_player(socket_client, g, m, lock);
        }
        else if(strncmp(message, "SIZE?", 5)==0){
            if (send_size_labyrinth(socket_client,games_no_start,message+5, lock)==-1){
            	perror("SIZE?");
            	return NULL;
            }
            
        }
        else if(strcmp(message, "UNREG***")==0){
            if(registered==0){
                if (send(socket_client,"DUNNO***",8,0)==-1){
                    perror("error send");
                    return NULL;
                }
            }else{
                pthread_mutex_lock(&lock);
                game * g = get_game(games_no_start, registered);
                if(delete_player(g->players, id_player)==-1){
                    if(send(socket_client,"DUNNO***",8,0)==-1){
                        perror("error send");
                        return NULL;
                    }
                    continue;
                }
                pthread_mutex_unlock(&lock);
                g->nb_player -= 1;
                if(send_unreg(socket_client, registered)==-1){
                    perror("UNREG");
                    return NULL;
                }
                registered = 0;
            }
        }
        else if(strcmp(message, "START***")==0){

        }
        else{
            printf("Message reçu non conforme : %s\n", message);
            close(socket_client);
            return NULL;
        }
    } 
    pthread_mutex_lock(&lock);
    game * game_play = get_game(games_no_start, registered);
    pthread_mutex_unlock(&lock);
    player * player = get_player(game_play->players, id_player);
    player->ready = 1;
    strcpy(player->ip, "###############");
    strncpy(player->ip, inet_ntoa(addr), strlen(inet_ntoa(addr)));
    printf("Start!");
    if(ready(game_play->players)){
        pthread_mutex_lock(&lock);
        delete_game(games_no_start, registered, 0);
        pthread_mutex_unlock(&lock);
        write(game_play->pipes[1],"",1);
    }else{
        while(!ready(game_play->players)){
            struct pollfd poll_fds[1];
            poll_fds[0].fd = game_play->pipes[1];
            poll_fds[0].events = POLLIN;
            poll(poll_fds, 1, 15000);
        }
    }
    printf("ready!\n");
    send_welco(socket_client, game_play);
    position_player(game_play->labyrinth, player);
    send_posit(socket_client, player);
    
    while(strcmp(message, "IQUIT***")){
        int recu = recv(socket_client, message, 250, 0);
        if(recu<=0){
            perror("error recv");
            return NULL;
        }
        message[recu] = '\0';
        if(VERB){
            printf("%s\n", message);
        }
        if(strncmp(message, "UPMOV", 5)==0){
            if(send_move(game_play,player,socket_client,message)==-1){
                perror("error send");
                return NULL;
            }
        }
        else if(strncmp(message, "RIMOV", 5)==0){
            if(send_move(game_play,player,socket_client,message)==-1){
                perror("error send");
                return NULL;
            }
        }
        else if(strncmp(message, "LEMOV", 5)==0){
            if(send_move(game_play,player,socket_client,message)==-1){
                perror("error send");
                return NULL;
            }
        }
        else if(strncmp(message, "DOMOV", 5)==0){
            if(send_move(game_play,player,socket_client,message)==-1){
                perror("error send");
                return NULL;
            }
        }
        else if(strncmp(message, "SEND?", 5)==0){
            char id[9];
            strncpy(id, message+6, 8);
            id[8] ='\0';
            struct player * pl = get_player(game_play->players, id);
            if(pl==NULL){
                if(send(socket_client,"NSEND***", 8, 0)==-1){
                    perror("error send");
                    return NULL;
                }
            }else{
                message[recu-3] = '\0';
                if(send_messp(pl->ip, pl->port, player->id, message+15)==-1){
                    if(send(socket_client,"NSEND***",8,0)==-1){
                        perror("error send");
                        return NULL;
                    }
                }
                else{
                    if(send(socket_client,"SEND!***",8,0)==-1){
                        perror("error send");
                        return NULL;
                    }

                }
            }
        }
        else if(strncmp(message, "MALL?", 5)==0){
            if(message[5]!=' ' || strcmp(message+recu-3, "***")!=0){
                perror("error Protocol");
                close(socket_client);
                return NULL;
            }
            message[recu-3] = '\0';
            if(send_messa(game_play->ip, game_play->port, player->id, message+6)==-1){
                close(socket_client);
                return NULL;
            }else{
                if(send(socket_client,"MALL!***",8,0)==-1){
                    perror("error send");
                    return NULL;
                }
            }
        }
    }
    return NULL;
}



int main(int argc, char * argv[]) {
    /*struct labyrinth * labyrinth = create_labyrinth(10, 10, 10);
    print_labyrinth(labyrinth);
    struct player p;
    char op[9];
    sprintf(op, "Joueur0%d", 1);
    strncpy(p.id,op,8);
    p.id[8]='\0';
    strncpy(p.port,"7896",4);
    p.port[4]='\0';
    sprintf(p.x, "000");
    sprintf(p.y, "001");
    int v = left_move(labyrinth, &p, "001");
    printf("%d %s %s %s\n", v, p.x, p.y, p.score);
    v = down_move(labyrinth, &p, "003");
    printf("%d %s %s %s\n", v, p.x, p.y, p.score);
    print_labyrinth(labyrinth);
    free_labyrinth(labyrinth);*/
    ip_multicast.s_addr = inet_addr("225.1.2.4");
    strncpy(port, argv[1], 4);
    port[4] = '\0'; 
    games_no_start = create_list_game();
    games_start = create_list_game();
    list_player* joueurs= create();
    for(int i=0; i<10; i++){
        char op[9];
        sprintf(op, "Joueur0%d", i);
        struct player * p = create_player(op, "1234");
        insertion(joueurs,p);
    }
    struct game *g1 = malloc(sizeof(* g1));
    if(g1==NULL){
        return -1;
    }
    g1->nb_player =10;
    g1->num = 1;
    g1->labyrinth = create_labyrinth(10, 10, 5);
    g1->players = joueurs;

    joueurs= create();
    for(int i=0; i<10; i++){
        char op[9];
        sprintf(op, "Joueur-%d", i);
        struct player * p = create_player(op, "1234");
        insertion(joueurs,p);
    }
    struct game *g2 = malloc(sizeof(* g2));
    if(g2==NULL){
        return -1;
    }
    g2->nb_player =10;
    g2->num = 8;
    g2->labyrinth = create_labyrinth(10, 10, 5);
    g2->players = joueurs;
    
    joueurs= create();
    struct game *g3 = malloc(sizeof(* g3));
    g3->nb_player = 0;
    g3->num = 3;
    g3->labyrinth = create_labyrinth(10, 10, 5);
    g3->players = joueurs;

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
                char *info = malloc(sizeof(int) + sizeof(adresse.sin_addr));
                memcpy(info, &socket_client, sizeof(int));
                memcpy(info+sizeof(int), &adresse.sin_addr, sizeof(adresse.sin_addr));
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
