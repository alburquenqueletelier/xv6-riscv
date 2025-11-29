#include "types.h" 
#include "param.h" 
#include "spinlock.h" 
#include "riscv.h"      
#include "memlayout.h"  
#include "proc.h" 
#include "defs.h"


static unsigned int kernel_seed = 1234; 

uint64 krnd(int total_tickets){
  if (total_tickets == 0){
    return 0;
  }
  // Linear Congruential: 
  // Xi+1 = (aXi + c) mod m
  // Con esto se da la sensación de que es aleatorio 
  // es decir, es Pseudo Aleatorio.
  // Usar total_tickets de tickets como modulo + 1 para generar siempre un ticket dentro del rango total_tickets de tickets
  unsigned int next_kernel_seed = (83U * kernel_seed + 41U);
  int rand = (int)(next_kernel_seed % total_tickets) + 1;
  kernel_seed = (unsigned int)rand;
  return rand;
}