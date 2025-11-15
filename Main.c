#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Net.h"
#include "Queue.h"

int main() {

    printf("\n----Proyecto 2 - TDA Net----\n");
    printf("Autores:\nJorge Andres Delgadillo Landeros\nAlejandro Ortega Abbadie\nNathalie Marin Lopez\n\n");

    net red = net_create();
    net_loadUsers(red, "red.txt");
    net_loadFriends(red, "friends.txt");

    queue q = queue_create();

    int opcion;
    char nombre[30];
    int edad;
    char genero;

    char nombrefila[30];
    user u;

    do {
        printf("\n=== MENU ===\n");
        printf("1. Mostrar red completa\n");
        printf("2. Mostrar lista de hombres\n");
        printf("3. Mostrar lista de mujeres\n");
        printf("4. Agregar usuario manualmente\n");
        printf("5. Agregar usuario a la cola\n");
        printf("6. Atender usuario en la cola\n");
        printf("7. Ver cola actual\n");
        printf("8. Guardar datos en archivo\n");
        printf("0. Salir\n");
        printf("Selecciona una opcion: ");
        scanf("%d", &opcion);
        getchar();

        switch (opcion) {
            case 1:
                printf("\n---RED COMPLETA---\n");
                net_print(red, FULL);
                break;

            case 2:
                printf("\n---LISTA DE HOMBRES---\n");
                net_print(red, BOYS);
                break;

            case 3:
                printf("\n---LISTA DE MUJERES---\n");
                net_print(red, GIRLS);
                break;

            case 4:
                printf("\n--- Agregar nuevo usuario ---\n");
                printf("Nombre: ");
                scanf("%s", nombre);
                printf("Edad: ");
                scanf("%d", &edad);
                printf("Genero (H/M): ");
                scanf(" %c", &genero);

                if (net_addUser(red, nombre, edad, genero))
                    printf("Usuario agregado correctamente.\n");
                else
                    printf("No se pudo agregar el usuario.\n");
                break;

            case 5:
                printf("\n--- Agregar usuario a la cola ---\n");
                printf("Nombre del usuario: ");
                scanf("%s", nombrefila);
                u = findUser(red, nombrefila);
                if (u) queue_enqueue(q, u);
                else printf("Usuario no encontrado.\n");
                break;

            case 6:
                printf("\n--- Atender usuario ---\n");
                u = queue_dequeue(q);
                if (u)
                    printf("Se atendio a: %s\n", u->username);
                else
                    printf("La cola esta vacia.\n");
                break;

            case 7:
                printf("\n--- Cola actual ---\n");
                queue_print(q);
                break;

            case 8:
                net_toTextFile(red, "output.txt");
                printf("Datos guardados.\n");
                break;

            case 0:
                printf("Saliendo...\n");
                break;

            default:
                printf("Opcion no valida.\n");
                break;
        }

    } while (opcion != 0);

    return 0;
}
