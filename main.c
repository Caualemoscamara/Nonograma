#include <stdio.h>
#include <stdlib.h>

#include "nonogram.h"
// Caua Lemos e Kevin caley Lauar Ferreira Quimatzoyaro

// programa para solucao do nanograma
// implementacao do nanograma
// validacao de dados com os testes dados
// nao podem haver erros ou leaks de memoria
// usar TADs
// ao completar com os testes fazer um relatorio como indicado no pdf do tp

int main () 
{
  int n;
  Nanograma *Nano;
  scanf("%d", &n);

  Nano = NonogramAllocate(n);
  

  Nano = NonogramReset(Nano);
  Nano = NonogramRead(Nano);


  NonogramPlay(Nano);
  NonogramFree(Nano);
 
  
  return 0;
} 
