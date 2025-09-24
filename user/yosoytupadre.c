#include "kernel/types.h"
#include "user/user.h"

int main (){

    int pid = fork();
    
    if (pid > 0){
        pid = wait((int *)0);
        printf("Hijo listo, padre saliendo...");
    } else 
    if (pid == 0){
        int childId = getpid();
        printf("Hola, soy el proceso hijo con id: %d\n", childId);
        int parentId = getppid();
        printf("Mi padre es: %d\n", parentId);
        exit(0);
    } else {
        printf("Error en el fork\n");
    }


    return 0;
}