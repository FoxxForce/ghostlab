# GhostLab

## Extensions :

### Mode ITEMS et CHEAT :
 
### Activation :
 
ITEMS : Seul le chef de partie peut l'activer en envoyant :
> ITMON***
 
Le serveur répond alors :
> ITMOK*** - si c'est bon
 
> DUNNO*** - si vous n'avez pas les droits
 
CHEAT : Seul le chef de partie peut l'activer en envoyant :
> CHEAT***
 
Le serveur répond alors :
> CHTOK*** - si c'est bon
 
> DUNNO*** - si vous n'avez pas les droits

### Commandes :
ITEM? :
 
> ITEM?*** - affiche l'inventaire d'items
 
Réponses :

> ITEM! item1 item2 item3*** - si c'est bon, item1,2 et 3 sont des entiers de taille 1
 
> ITOFF*** - si le mode ITEMS n'est pas activé
 
ITTEL :
 
> ITTEL x y*** - se téléporte aux coordonnées x y, avec x et y des entiers de taille 3
 
Réponses :

> TELOK x y*** - si c'est bon, avec x et y des entiers de taille 3
 
> NOITM*** - si vous ne possédez pas d'item téléportation
 
> DUNNO*** - si c'est un emplacement impossible (l'item n'est pas consommé)

> ITOFF*** - si le mode ITEMS n'est pas activé
 
ITBON :
 
> ITBON*** - active un item bonus qui augmente les prochains points obtenus par la capture de fantomes, les points sont multipliés par le nombre de fantomes attrapés. Ne dure qu'un déplacement.
 
Réponses :

> BONOK*** - si c'est bon
 
> NOITM*** - si vous ne possédez pas d'item bonus
 
> DUNNO*** - si un bonus est toujours actif

> ITOFF*** - si le mode ITEMS n'est pas activé
 
ITTRA :
 
> ITTRA x y*** - pose un piège à l'emplacement x y, avec x et y des entiers de taille 3
 
Réponses :

> TRAOK x y*** - si c'est bon, avec x et y des entiers de taille 3
 
> NOITM*** - si vous ne possédez pas d'item trap
 
> DUNNO*** - si c'est un emplacement impossible (l'item n'est pas consommé)

> ITOFF*** - si le mode ITEMS n'est pas activé
 
KILLF :
 
> KILLF*** - récupère tous les fantomes dans la partie, et termine la partie
 
Réponses :

> KILAL id p*** - si c'est bon, avec id(l'id de l'utilisateur) caractères de taille 8 et p(le score) caractères de taille 4
 
>FGONE id p+++ - message multi diffusé pour alerter de l'obtention des fantomes, avec id(l'id de l'utilisateur) caractères de taille 8 et p(le score) caractères de taille 4

> CHOFF*** - si le mode CHEAT n'est pas activé
 
LABSH :
 
> LABSH*** - affiche le labyrinthe courant
 
Réponses :

> SHOW! h w lab*** - si c'est bon, avec h et w des entiers de taille 2 et lab une suite de caractère de taille h*w

> CHOFF*** - si le mode CHEAT n'est pas activé

GODME :
 
> GODME*** - rend insensible aux pièges
 
Réponses :

> GODON*** - si c'est bon

> ACTIF*** - si le god mode est déjà actif

> CHOFF*** - si le mode CHEAT n'est pas activé
 
UNGOD :
 
> GODME*** - rend insensible aux pièges
 
Réponses :

> GDOFF*** - si c'est bon

> NOTON*** - si le god mode n'était pas activé

> CHOFF*** - si le mode CHEAT n'est pas activé
 
GIVCH :
 
> GIVCH id*** - donne le cheat mode à un joueur avec id son identifiant sur 8 caractères
 
Réponses :

> GAVE! id*** - si c'est bon, avec id étant l'id du destinataire sur 8 caractères, MESSP est aussi envoyé pour l'avertir

> HASCH*** - si le destinataire a déjà le cheat mode
 
> NOPLY*** - si aucun joueur ne correspond à l'id

> CHOFF*** - si le mode CHEAT n'est pas activé
 
ITINF :
 
> ITINF*** - items illimités, seulement activable dans le mode ITEMS et en possédant le cheat mode
 
Réponses :

> INFON*** - si c'est bon

> ACTIF*** - si il est déjà actif

> CHOFF*** - si le mode CHEAT n'est pas activé

> ITOFF*** - si le mode ITEMS n'est pas actif
 
NOINF :
 
> NOINF*** - désactive le mode items illimités
 
Réponses :

> INOFF*** - si c'est bon

> NOTON*** - si il n'était pas activé

> CHOFF*** - si le mode CHEAT n'est pas activé

> ITOFF*** - si le mode ITEMS n'est pas actif