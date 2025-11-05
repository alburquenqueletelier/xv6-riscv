#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char **argv)
{

    int num_proc;
    if (argc <= 1){
        num_proc = 10;
    } else {
        num_proc = atoi(argv[1]);
    }
    printf("Comenzando proceso padre\n");
    printf("Se crearan %d procesos hijos\n", num_proc);

    int lock_pipe[2];
    // 1. Crear el pipe que funcionará como el candado
    if (pipe(lock_pipe) < 0)
    {
        printf("Error al crear el pipe (lock)\n");
        exit(-1);
    }
    // 2. Inicializar el candado: Escribir 1 byte para liberarlo
    if (write(lock_pipe[1], "L", 1) != 1)
    {
        printf("Error al inicializar el lock\n");
        exit(-1);
    }

    for (int i = 0; i < num_proc; i++)
    {
        int pid = fork();

        if (pid == 0)
        {
            char token;
            int my_tickets = settickets(50 * i);
            int parent_id = getppid();
            int my_pid = getpid();

            // Una pausa para esperar a que todos los hijos estén listos
            // no es óptimo porque toma la cpu, pero es fácil de implementar
            pause(75); // ajustar para que calce mejor. NO Óptimo

            // Sección crítica // (la terminal)
            // Obliga a que cada hijo imprima antes de que comienze a imprimir otro.
            read(lock_pipe[0], &token, 1);
            printf("Hola soy el hijo de proc pid %d y mi pid es: %d\n", parent_id, my_pid);
            printf("Mis tickets son: %d\n ", my_tickets);
            printf("N° de veces seleccionado para usar CPU: %d\n \n", getrunslices());
            write(lock_pipe[1], "L", 1);
            // Sección crítica //
            exit(0);
        }
        else if (pid < 0)
        {
            printf("Error en el fork\n");
            exit(-1);
        }
    }

    close(lock_pipe[0]);
    close(lock_pipe[1]);

    for (int i = 0; i < num_proc; i++)
    {
        wait((int *)0);
    }

    printf("Termino proceso padre\n");

    return 0;
}