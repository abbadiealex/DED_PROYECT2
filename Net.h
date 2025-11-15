#ifndef NET_H
#define NET_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { FALSE, TRUE } Bool;
typedef struct strUsuario* user;
typedef struct str_net* net;

//ESTRUCTURAS PRINCIPALES
struct strUsuario {
    char username[30];
    int edad;
    char genero; //H o M

    struct strUsuario* global_next;
    struct strUsuario* gender_next;
    struct strUsuario* gender_prev;

    int followCount;
    struct strUsuario* follows[4];
};

struct str_net {
    user list;
    user list_male;
    user list_female;
    int user_count;
    int male_count;
    int female_count;
};

//FUNCIONES PRINCIPALES
net net_create();
user findUser(net n, char username[]);
Bool net_addUser(net n, char username[], int edad, char genero);
Bool net_follow(net n, char username1[], char username2[]);
Bool net_delUser(net n, char username[]);
void net_print(net n, int mode);
void net_toTextFile(net n, char filename[]);
void net_loadUsers(net n, char filename[]);
void net_loadFriends(net n, char filename[]);

#define FULL  0
#define BOYS  1
#define GIRLS 2

#endif
