#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Net.h"

//Crear red vacia
net net_create() {
    net n = (net) malloc(sizeof(struct str_net));
    n->list = NULL;
    n->list_male = NULL;
    n->list_female = NULL;
    n->user_count = n->male_count = n->female_count = 0;
    return n;
}

//Buscar usuario
user findUser(net n, char username[]) {
    user temp = n->list;
    while (temp != NULL) {
        if (strcmp(temp->username, username) == 0)
            return temp;
        temp = temp->global_next;
    }
    return NULL;
}

//Insertar ordenado en lista de genero
void insertInGenderList(user *head, user nuevo) {
    if (*head == NULL) {
        *head = nuevo;
    } else if (nuevo->edad < (*head)->edad) {
        nuevo->gender_next = *head;
        (*head)->gender_prev = nuevo;
        *head = nuevo;
    } else {
        user temp = *head;
        while (temp->gender_next != NULL && temp->gender_next->edad < nuevo->edad)
            temp = temp->gender_next;

        nuevo->gender_next = temp->gender_next;
        nuevo->gender_prev = temp;

        if (temp->gender_next != NULL)
            temp->gender_next->gender_prev = nuevo;

        temp->gender_next = nuevo;
    }
}

//Agregar Usuario
Bool net_addUser (net n, char username[], int edad, char genero){
    if (findUser(n, username)!= NULL) return FALSE;
    if (genero!= 'H' && genero!= 'M') return FALSE;

    user new= (user)malloc(sizeof(struct strUsuario));

    new->edad = edad;
    new->genero = genero;
    strcpy(new->username, username);
    new->gender_next= NULL;
    new->gender_prev= NULL;
    new->global_next= NULL;
    new->followCount= 0;

    for (int i= 0; i < 4;i++) new->follows[i] = NULL;

    new->global_next = n->list;
    n->list = new;

    if (genero == 'H') {
        insertInGenderList(&n->list_male, new);
        n->male_count++;
    } else{
        insertInGenderList(&n->list_female, new);
        n->female_count++;
    }
    n->user_count++;

    return TRUE;
}

// seguir a otro usuario
Bool net_follow(net n, char username1[], char username2[]) {
    if (strcmp(username1, username2) == 0) return FALSE;

    user u1 = findUser(n, username1);
    user u2 = findUser(n, username2);
    if (u1 == NULL || u2 == NULL) return FALSE;

    int firstNull = -1;
    for (int i = 0; i < u1->followCount; i++) {
        if (u1->follows[i] == u2) return FALSE;
        if (u1->follows[i] == NULL && firstNull == -1) firstNull = i;
    }

    if (u1->followCount < 4) {
        if (firstNull != -1) u1->follows[firstNull] = u2;
        else u1->follows[u1->followCount++] = u2;

        printf("%s ahora sigue a %s\n", username1, username2);
        return TRUE;
    }

    if (firstNull != -1) {
        u1->follows[firstNull] = u2;
        printf("%s ahora sigue a %s\n", username1, username2);
        return TRUE;
    }

    return FALSE;
}

// eliminar usuario
Bool net_delUser(net n, char username[]) {
    user target = findUser(n, username);
    if (target == NULL) return FALSE;

    if (n->list == target) {
        n->list = target->global_next;
    } else {
        user g = n->list;
        while (g && g->global_next != target) g = g->global_next;
        if (g) g->global_next = target->global_next;
    }

    user *head = (target->genero == 'H') ? &n->list_male : &n->list_female;
    if (target->gender_prev) target->gender_prev->gender_next = target->gender_next;
    else *head = target->gender_next;
    if (target->gender_next) target->gender_next->gender_prev = target->gender_prev;

    user t = n->list;
    while (t) {
        int w = 0;
        for (int r = 0; r < t->followCount; r++) {
            if (t->follows[r] != target && t->follows[r] != NULL) {
                t->follows[w++] = t->follows[r];
            }
        }
        for (int r = w; r < t->followCount; r++) t->follows[r] = NULL;
        t->followCount = w;
        t = t->global_next;
    }

    n->user_count--;
    if (target->genero == 'H') n->male_count--;
    else n->female_count--;

    free(target);
    printf("Usuario %s eliminado.\n", username);
    return TRUE;
}

// imprimir
void net_print(net n, int mode) {
    if (mode == FULL) {
        user temp = n->list;
        while (temp != NULL) {
            int c = 0;
            for (int i = 0; i < temp->followCount; i++)
                if (temp->follows[i] != NULL) c++;

            if (c == 0) {
                printf("User %s does not follow anyone yet.\n", temp->username);
            } else {
                printf("User %s follows %d user(s):\n", temp->username, c);
                int k = 1;
                for (int i = 0; i < temp->followCount; i++) {
                    if (temp->follows[i] != NULL)
                        printf("%d) %s\n", k++, temp->follows[i]->username);
                }
            }
            temp = temp->global_next;
        }
    } 
    else if (mode == BOYS) {
        printf("List of boys sorted by age:\n");
        user t = n->list_male;
        while (t != NULL) {
            printf("%s\n", t->username);
            t = t->gender_next;
        }
    } 
    else if (mode == GIRLS) {
        printf("List of girls sorted by age:\n");
        user t = n->list_female;
        while (t != NULL) {
            printf("%s\n", t->username);
            t = t->gender_next;
        }
    }
}

void net_toTextFile(net n, char filename[]) {
    FILE *file= fopen(filename, "w");

    if (file==NULL) {
        perror("Error al abrir archivo\n");
        return;
    }

    fprintf(file, "Net has %d users\n", n->user_count);

    user current= n->list;
    while (current != NULL) {
        fprintf(file, "%s", current->username);

        for (int i=0; i < current->followCount;i++) {
            if (current->follows[i] != NULL) {
                fprintf(file, "\t%s", current->follows[i]->username);
            }
        }
        fprintf(file, "\n");

        current= current->global_next;
    }

    fclose(file);
    printf("Usuarios guardados en %s\n", filename);
}

void net_loadUsers(net n, char filename[]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error al abrir archivo\n");
        return;
    }

    int num;
    fscanf(file, "%d", &num);

    for (int i=0; i <num; i++) {
        char username[30];
        int edad;
        char genero;

        if (fscanf(file, "%s %d %c", username, &edad, &genero) == 3) {
            net_addUser(n, username, edad, genero);
        } else {
            printf("Error leyendo usuarios\n");
            break;
        }
    }

    fclose(file);
}

void net_loadFriends(net n, char filename[]){
    FILE *file = fopen(filename, "r");
    if (file==NULL) {
        perror("Error al abrir archivo\n");
        return;
    }

    char usuario1[30];
    char usuario2[30];

    while (fscanf(file, "%s %s", usuario1, usuario2) == 2) {
        if (!net_follow(n, usuario1, usuario2))
            printf("Error al cargar follow\n");
    }

    fclose(file);
}
