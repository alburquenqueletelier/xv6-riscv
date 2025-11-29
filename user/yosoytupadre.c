#include "kernel/types.h"
#include "user/user.h"

int main()
{

    printf("========================getppid============================\n");
    int pid = fork();

    if (pid > 0)
    {
        pid = wait((int *)0);
        printf("Hijo listo, padre saliendo...\n");
    }
    else if (pid == 0)
    {
        int childId = getpid();
        printf("Hola, soy el proceso hijo con id: %d\n", childId);
        int parentId = getppid();
        printf("Mi padre es: %d\n", parentId);
        exit(0);
    }
    else
    {
        printf("Error en el fork\n");
    }

    printf("=========================getancestor===========================\n");

    int pid2 = fork();
    if (pid2 > 0)
    {
        pid2 = wait((int *)0);
        printf("Hijo listo, padre principal saliendo...\n");
    }
    else if (pid2 == 0)
    {
        int pid3 = fork();

        if (pid3 > 0)
        {
            pid3 = wait((int *)0);
            printf("Hijo listo, padre id: %d saliendo...\n", pid3);
        }
        else if (pid3 == 0)
        {
            int abuelo = getancestor(2);
            int padre = getancestor(1);
            int yo = getancestor(0);
            printf("Hola, soy el nieto y mi pid es: %d \n", yo);
            printf("Mi padre es pid: %d \n", padre);
            printf("Mi abuelo es pid: %d \n", abuelo);
            exit(0);
        }
        else
        {
            printf("Error en el fork\n");
        }
    }
    else
    {
        printf("Error en el fork\n");
    }
    printf("====================================================\n");

    return 0;
}