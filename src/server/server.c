#include "../../include/server.h"


uint8_t nb_games = 2;
game games; // faire une liste de game


void * connexion(void *info){
    char message[1024];
    int socket_client;
    memcpy(&socket_client, info, sizeof(int));
    free(info);

    sprintf(message, "GAMES %u***", nb_games);
    int env = send(socket_client, message, strlen(message), 0);
    if(env==-1){
        perror("error send");
        return NULL;
    }

    int recu = recv(socket_client, message, 5, 0);
    if(recu<=0){
        perror("error recv");
        return NULL;
    }
    message[recu] = '\0';
    if(strcmp(message, "NEWPL")==0){

    }
    else if(strcmp(message, "REGIS")==0){
        
    }
    else if(strcmp(message, "GAME?")==0){
        
    }
    else{
        printf("Message reçu non conforme : %s\n", message);
        close(socket_client);
        return NULL;
    }
    return NULL;
}

int main(int argc, char * argv[]) {
    games.num = 1;
    games.nb_player = 10;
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