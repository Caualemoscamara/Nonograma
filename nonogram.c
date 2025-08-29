#include <stdlib.h>
#include <stdio.h>
#include<math.h>
#include<string.h>
#include<stdbool.h>

#include "nonogram.h" // faz o l
// recebe por fora a dimensao

#define MAX_COMBINATIONS 1000

int results[MAX_COMBINATIONS][100]; // Bidimensional array to store combinations
int resultCount = 0; // Count of valid combinations stored

Nanograma* NonogramAllocate(int n)//confere
{  
  // struct allocada
    Nanograma *Nano = malloc(sizeof(Nanograma));
    Nano->tam = n;
    Nano->solution = 0;

    Nano->solutions = malloc(0);  // inicializa com 0
    Nano->num_solutions = 0;

//Define o número máximo de regras por linha ou coluna
    int x = n;
  
    if(x % 2 == 0)
    {
        x -= 1;
    }
    if (n == 3)
    {
        x = 2;
    }
    else if(n == 2)
    {
        x = 1;
    }
  
    Nano->regrasPorLinha = x;
//------------------------------------------------------
    

    Nano->mat = malloc (n*sizeof(int*));
    
    for (int i = 0 ; i < n; i++){
      Nano->mat[i] = malloc (n*sizeof(int));
    }
    

  Nano->regrasCol = malloc(n*sizeof(int*));
  for (int i = 0; i < n; i++) // possivelmente mudar o 5 pra algo variavel apos consideracao futura // alterado 1/8/25 para 6 com base em deixar verificacao de completude de regras com -1 ou 1 no ultimo indice
  {
    Nano->regrasCol[i] = malloc(6*sizeof(int));
  }


  Nano->regrasLin = malloc(n*sizeof(int*));
  for (int i = 0; i < n; i++) // possivelmente mudar o 5 pra algo variavel apos consideracao futura
  {
    Nano->regrasLin[i] = malloc(6*sizeof(int));
  }

  Nano->qtdRegras = malloc(2 * sizeof(int*));
  for(int i = 0; i < 2; i++)
  {
    Nano->qtdRegras[i] = malloc(n * sizeof(int));
  }

  Nano->secoesTotais = malloc((2 * Nano->tam) * sizeof(int));

  return Nano;
}

// mudei para ca por erros
// libera tudo no fin kkk
void free_solutions(int ***solutions, int num_solutions, int size) {
    for (int i = 0; i < num_solutions; i++) {
        for (int j = 0; j < size; j++) {
            free(solutions[i][j]);
        }
        free(solutions[i]);
    }
    free(solutions);
}



Nanograma* NonogramFree(Nanograma *Nano)
{
    // Libera matriz principal e matriz de regras
    for(int i = 0; i < Nano->tam; i++)
    {
      free(Nano->mat[i]);
    }
    free(Nano->mat);
  
    // regras da coluna
    for (int i = 0; i < Nano->tam; i++) // mudado o 6
    {
      free(Nano->regrasCol[i]);
    }
    free(Nano->regrasCol);

    // regras das linhas
    for (int i = 0; i < Nano->tam; i++)
    {
      free(Nano->regrasLin[i]);
    }
    free(Nano->regrasLin);

    //qtdRegras
    for(int i = 0; i < 2; i++)
    {
      free(Nano->qtdRegras[i]);
    }
    free(Nano->qtdRegras);

    free(Nano->secoesTotais);

    // mudado para ca
    free_solutions(Nano->solutions, Nano->num_solutions, Nano->tam);

    // Finalmente, libera struct Nano
    free(Nano);

    //printf("flag 5\n");
    return NULL;
}

Nanograma* NonogramRead(Nanograma *Nano)
{

    for (int i = 0; i < Nano->tam; i++)
    {   
        int verify;

        scanf("%d",&verify);
        Nano->qtdRegras[0][i] = verify;

        if(verify > Nano->regrasPorLinha)
        {
            printf ("\nquantidade de regras invalida\n");
            exit(1);
        }
        
        for (int j = 0; j < verify; j++)
        {
            scanf("%d",&Nano->regrasCol[i][j]); // 6 * n 
        }
        
        Nano->regrasCol [i][5] = -1;
    }

    for (int j = 0; j<Nano->tam;j++){
        int x = 0;
        int y = 0;
        for(int ç = 0; ç < 5;ç++)
        {
          x+=Nano->regrasLin[j][ç];
          y+=Nano->regrasCol[j][ç];
          if (y > Nano->tam || x > Nano->tam)
          {
              printf("invalid input nas regras\n");
              exit(2);
            
          }
        }

    }


    for (int i = 0; i < Nano->tam; i++)
    {
        int verify;
        
        scanf("%d",&verify);
        Nano->qtdRegras[1][i] = verify;
        if (verify > Nano->regrasPorLinha)
        {
            printf ("\nquantidade de regras invalida\n");
            exit(1);
        }
        for (int j = 0; j < verify; j++)
        {
            scanf("%d", &Nano->regrasLin[i][j]); // 5 * n 
        }

        Nano->regrasLin[i][5] = -1;
    }
return Nano;
}

// nao feito
bool NanogramaSol_fin (Nanograma *Nano){
  return true;
}

// inicializa em 0
Nanograma *NonogramReset(Nanograma* Nano)//confere
{
  int x = Nano->tam;
  for(int i = 0; i < x; i++)
  {
    for(int j = 0; j < x; j++)
    {
      Nano->mat[i][j] = -1;
    }
  }
  
  return Nano;
}

// Alterei para os símbolos
void PrintNonogram(Nanograma* Nano)//confere
{
  int x = Nano->tam;
  //printf("A matriz em questão é:\n");
  for(int i = 0; i < x; i++)
  {
    for(int j = 0; j < x; j++)
    {
      if(Nano->mat[i][j] == 1)
      {
        printf("* ");
      }
      else if(Nano->mat[i][j] == 0)
      {
        printf(". ");
      }
      else if(Nano->mat[i][j] == -1)
      {
        printf("- ");
      }
    }
    printf("\n");
  }
  printf("\n");

}

void NonogramPlay(Nanograma *Nano)
{
  
  base0(Nano);

  
  for(int i = 0; i < 30; i++)
  {
    
    for(int j = 0; j < Nano->tam; j++)
    {
      verificaCoL_fill(Nano, j);
          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;
      verificaLin_fill(Nano, j);
          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;
    }
    
    placeOnes(Nano);
          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;
    borderSquares(Nano);
          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;
    setSections(Nano);
          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;
    closeSections(Nano);
          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;
    fillOnes(Nano);
          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;

    borderSquaresRC(Nano);
          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;
    borderSquaresRL(Nano);
          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;
    checkCompletionC(Nano);
          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;
    checkCompletionL(Nano);
          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;

    possibilities(Nano);
          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;

    
    
    
    possibilitiesL(Nano);

          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;
    possibilities(Nano);
          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;
    possibilitiesL(Nano);
          if (checkFinish(Nano) == true){
            
            printf("SOLUTION %d:\n",(Nano->solution + 1));
            Nano->solution++;
            PrintNonogram(Nano);
          }
        break;
  }

 

 int test = 0;



  for (int ç= 0; ç< Nano->tam;ç++){
    for(int ll= 0; ll<Nano->tam;ll++)
      if (Nano->mat[ç][ll] == -1){
        iterativeParteun(Nano);
        
        break;
      }
  }
  if (Nano->solution == 0 && test == 0){
    printf("No solution was found!\n");
  }
  else{
    printf("Total of solutions: %d\n",Nano->solution);
  }
  
  
 //PrintNonogram(Nano);
}
//-------------------------------------------------------------------------------------------
bool validateSolution (Nanograma* Nano)
{
  //Checa se a matriz está completa, antes de tudo
  if(checkCompletion(Nano) == false)
  {
    return false;
  }

  int countLC[2] = {0, 0}; // se asterisco  ++ indice 1 , else ++ ponto

  //Itera sobre todas as linhas da matriz
  for(int i = 0; i < Nano->tam; i++)
  {
    //Itera sobre todas as colunas da matriz
    for(int j = 0; j < Nano->tam; j++)
    {
      //conta os valores da respectiva linha ou coluna, resultando no múmero de espaços coloridos e vazios,
      //já que colorido = 1 e não colorido = 0 na matriz
      if(Nano->mat[i][j] == 1)
      {
        countLC[0]++;
      }
      else if(Nano->mat[i][j] == 0)
      {
        countLC[1]++;
      }
    }
    // contador

    //Função que mostra quantos quadros devem ser coloridos(countL[0]) e quantos devem ser deixados em branco(countL[1])
    //De acordo com as regras da da matriz
    int countChecker[2];
    CountLC(Nano, 'l', i, countChecker);

    //Compara os valores countChecker(Valores corretos) com CountL(Valores na matriz)
    if(countChecker[0] != countLC[0] || countChecker[1] != countLC[1])
    {
      //Apagar o print depois do debug
      printf("Erros acima na linha %d\n", i);
      return false;
    }
    
  }
  //----------------------------------------------------------------------------------------------------------------

  //Reinicializar os valores para reciclar a matriz e contar as colunas
  countLC[0] = 0;
  countLC[1] = 0;

  //Itera sobre todas as colunas da matriz
  for(int j = 0; j < Nano->tam; j++)
  {
    //Itera sobre todas as linhas da matriz
    for(int i = 0; i < Nano->tam; i++)
    {
      //conta os valores da respectiva linha ou coluna, resultando no múmero de espaços coloridos e vazios,
      //já que colorido = 1 e não colorido = 0 na matriz
      if(Nano->mat[i][j] == 1)
      {
        countLC[0]++;
      }
      else if(Nano->mat[i][j] == 0)
      {
        countLC[1]++;
      }
    }

    //Função que mostra quantos quadros devem ser coloridos(countL[0]) e quantos devem ser deixados em branco(countL[1])
    //De acordo com as regras da da matriz
    int countChecker[2];
    CountLC(Nano, 'c', j, countChecker);

    //Compara os valores countChecker(Valores corretos, de acordo com as regras) com CountL(Valores na matriz)
    if(countChecker[0] != countLC[0] || countChecker[1] != countLC[1])
    {
      printf("Erros acima na coluna %d\n", j);
      return false;
    }
    //----------------------------------------------------------------------------------------------------------------
  }
  return true;
}

bool checkCompletion(Nanograma* Nano)
{
  //Checa se ainda tem algum -1 presente na função
  for(int i = 0; i < Nano->tam; i++)
  {
    for(int j = 0; j < Nano->tam; j++)
    {
      if(Nano->mat[i][j] == -1)
      {
        return false;
      }
    }
  }
  return true;
}

bool NonogramValidatorLin_Col(Nanograma* Nano) // verificador de solucoes
{
 return true;
}

// ---------------------------------------------------------------------------------------------------
void verificaCoL_fill(Nanograma *Nano, int coluna)
{
  //Checa o número exato de asteriscos que a coluna deve ter e armazena em Checker[0]
  int Checker[2];
  CountLC(Nano, 'c', coluna, Checker);
  //Contará o número de asteriscos na coluna correspondente
  int soma = 0;

  //Conta o número de asteriscos na coluna
  for(int i = 0; i < Nano->tam; i++)
  {
    if(Nano->mat[i][coluna] == 1)
    {
      soma++;
    }
  }

  //Caso o número de asteriscos seja o mesmo das regras, preenche os termos restantes na linha por 0(.)
  //printf(" valor de comparacao %d\n",Checker[0]);
  if(soma == Checker[0])
  {
    for(int i = 0; i < Nano->tam; i++)
    {
      if(Nano->mat[i][coluna] == -1)
      {
        Nano->mat[i][coluna] = 0;
      }
    }
  }
  Checker[0] = 0;
  Checker[1] = 0;
}
// --------------------------------------------------------------------------------------------------
void verificaLin_fill(Nanograma *Nano, int linha)
{
  //verificar se a linha completou a regra
  //caso sim, pontuar o resto

  //Checa o número exato de asteriscos que a linha deve ter e armazena em Checker[0]
  int Checker[2];
  CountLC(Nano, 'l', linha, Checker);
  //Contará o número de asteriscos na linha correspondente
  int soma = 0;

  //Conta o número de asteriscos na linha
  for(int j = 0; j < Nano->tam; j++)
  {
    if(Nano->mat[linha][j] == 1)
    {
      soma++;
    }
  }

  //Caso o número de asteriscos seja o mesmo das regras, preenche os termos restantes na linha por 0(.)
  if(soma == Checker[0])
  {
    for(int j = 0; j < Nano->tam; j++)
    {
      if(Nano->mat[linha][j] == -1)
      {
        Nano->mat[linha][j] = 0;
      }
    }
  }
  Checker[0] = 0;
  Checker[1] = 0;
}

void iterativeSolution()
{

} // usar quando todas opcoes de regras iguais

void CountLC(Nanograma* Nano, char x, int num, int valores[])
{
  //int valores[2] = {0,0};
  valores[0] = 0;
  valores[1] = 0;//mudado de 0 para in dia 21 de jan
  
  if(x == 'l' || x == 'L')
  {
    if(Nano->qtdRegras[1][num] == 1)
    {
    valores[0] = Nano->regrasLin[num][0];
    valores[1] = Nano->tam - valores[0];
    return;
    }

    for(int i = 0; i < 5; i++)
    {
        valores[0] += Nano->regrasLin[num][i];
    }
  }

  else if(x == 'c' || x == 'C')
  {
    if(Nano->qtdRegras[0][num] == 1)
    {
    valores[0] = Nano->regrasCol[num][0];
    valores[1] = Nano->tam - valores[0];
    return;
    }
    for(int i = 0; i < 5; i++) // possivel mudar dps de modificacao regras
    {
      valores[0] += Nano->regrasCol[num][i];
    }    
  }

  valores[1] = Nano->tam - valores[0];

}


// testar dps 
void base0(Nanograma *Nano)
{
  // verificacao de regras col 0
  for(int i = 0; i < Nano->tam; i++)
  {
    if(Nano->regrasCol[i][0] == 0)
    {
      for(int j = 0; j < Nano->tam; j++)
      {
        Nano->mat[j][i] = 0;
      }
    }
      
  }

  // verificacao de regras 0 para lin

  for(int i = 0; i < Nano->tam; i++)
  {
    if(Nano->regrasLin[i][0] == 0)
    {
      for(int j = 0; j < Nano->tam; j++)
      {
        Nano->mat[i][j] = 0;
      }
    }
  }

}


void placeOnes(Nanograma* Nano)
{
  //Para coluna cheia de asteriscos
  for(int j = 0; j < Nano->tam; j++)
  {
    if(Nano->regrasCol[j][0] == Nano->tam)
    {
      for(int i = 0; i < Nano->tam; i++)
      {
        Nano->mat[i][j] = 1;
      }
      continue;
    }
  }
//----------------------------------------------
  //Para linhas cheias de asteriscos
  for(int j = 0; j < Nano->tam; j++)
  {
    if(Nano->regrasLin[j][0] == Nano->tam)
    {
      for(int i = 0; i < Nano->tam; i++)
      {
        Nano->mat[j][i] = 1;
      }
      continue;
    }
  }
//--------------------------------------------------------------------
  //Preenche coluna com apenas uma possibilidade
  for(int j = 0; j < Nano->tam; j++)
  {
    int rulesSum[2];
    CountLC(Nano, 'c', j, rulesSum);
    int counter = 0;
    if(((rulesSum[0] + (Nano->qtdRegras[0][j] - 1)) == Nano->tam) && (Nano->qtdRegras[0][j] > 1))
    {
      for(int i = 0; i < Nano->qtdRegras[0][j]; i++)
      {
        for(int k = 0; k < Nano->regrasCol[j][i]; k++) // 2x
        {
          if(Nano->mat[counter][j] == -1)
          {
            Nano->mat[counter][j] = 1;
            
          }
          counter++;
        }
        if(counter >= Nano->tam)
        {
          break;
        }
        if(Nano->mat[counter][j] == -1)
        {
          Nano->mat[counter][j] = 0;
          
        }
        counter++;
      }
    }
    rulesSum[0] = 0;
    rulesSum[1] = 0;
    counter = 0;
  }
//----------------------------------------------------------------------------------------
  //Preenche Linha com apenas uma possibilidade
  for(int j = 0; j < Nano->tam; j++)
  {
    int rulesSum1[2];
    int counter = 0;
    CountLC(Nano, 'l', j, rulesSum1);
    if(Nano->tam == rulesSum1[0] + (Nano->qtdRegras[1][j] - 1) && Nano->qtdRegras[1][j] > 1)
      {
        for(int i = 0; i < Nano->qtdRegras[1][j]; i++)
        {
          for(int k = 0; k < Nano->regrasLin[j][i]; k++)
          {
            if(Nano->mat[j][counter] == -1)
            {
              Nano->mat[j][counter] = 1;
            }
            counter++;
          }
          if(counter >= Nano->tam)
          {
            break;
          }
          if(Nano->mat[j][counter] == -1)
          {
            Nano->mat[j][counter] = 0;
          }
          counter++;
        }
        counter = 0;
      }
  }
//-----------------------------------------------------------------------------------------------
  //Preenche asteriscos certeiros com apenas uma regra em colunas
  for(int j = 0; j < Nano->tam; j++)
  {
    if(Nano->qtdRegras[0][j] == 1 && Nano->regrasCol[j][0] > Nano->tam / 2) 
    {
      for(int i = (Nano->tam - Nano->regrasCol[j][0]); i < (Nano->tam - (Nano->tam - Nano->regrasCol[j][0])); i++)
      {
        if(Nano->mat[i][j] == -1)
        {
          Nano->mat[i][j] = 1;
        }
      }
    }
  }
//--------------------------------------------------------------------------------------------------------

  //Preenche asteriscos certeiros com apenas uma regra em linhas
  for(int j = 0; j < Nano->tam; j++)
  {
    if(Nano->qtdRegras[1][j] == 1 && Nano->regrasLin[j][0] > Nano->tam / 2)
    {
      for(int i = (Nano->tam - Nano->regrasLin[j][0]); i < (Nano->tam - (Nano->tam - Nano->regrasLin[j][0])); i++)
      {
        if(Nano->mat[j][i] == -1)
        {
        Nano->mat[j][i] = 1;
        }
      }
    }
  }
//---------------------------------------------------------------------------------------------------------    
}

void borderSquares(Nanograma* Nano)// tratado para primeiras regras, tratar para últimas
{ 
  for(int i = 0; i < Nano->tam; i++)
  {
    if(Nano->regrasCol[i][5] == -1)
    {
    //Preenche asteriscos certeiros na borda de cada coluna
    //printf("iteracao border %d\n",i);
    //printf(" entrada Nano->mat[0][%d] = %d\n",i, Nano->mat[0][i]);
    if(Nano->mat[0][i] == 1)
    {
       //printf(" saida Nano->mat[0][%d] = %d\n",i, Nano->mat[0][i]);
      int counter = 0;
       //printf("Counter inicializado\n");
      for(int j = 0; j < Nano->regrasCol[i][0]; j++)
      {
        //printf("RegrasCol[i][0] = %d\n", Nano->regrasCol[i][0]);
        if(Nano->mat[j][i] == -1)
        {
          Nano->mat[j][i] = 1;
        }
        //printf("counter e = %d\n",counter);
        //printf( "j =%d i = %d\n",j,i);
        counter++;
      }
      //printf("counter e = %d\n",counter);
      Nano->mat[counter][i] = 0;
      counter = 0;
    }

    //printf("Chegou\n");
    bool inLineOccurrence = false;
    for(int j = 0; j < Nano->tam; j++)
    {
      //printf("j inline = %d\n",j);
      if(Nano->mat[j][i - 1] == 0 && Nano->mat[j][i] == 1 && i != 0 && inLineOccurrence == false)
      {
        for(int k = 0; k < Nano->regrasCol[i][0]; k++)
        {
          if(Nano->mat[j + k][i] == -1)
          {
            Nano->mat[j + k][i] = 1;
          }
        }
        inLineOccurrence = true;
      }
    }
    //printf("Cauã estava errado\n");
  }
  }
//------------------------------------------------------------------------------------
    //Preenche asteriscos certeiros na borda de cada linha
    
  for(int i = 0; i < Nano->tam; i++)
  {
    if(Nano->regrasLin[i][5] == -1)
    {
      if(Nano->mat[i][0] == 1)
      {
        int counter = 0;
        for(int j = 0; j < Nano->regrasLin[i][0]; j++)
        {
          if(Nano->mat[i][j] == -1)
          {
            Nano->mat[i][j] = 1;
          }
          counter++;
        }
        Nano->mat[i][counter] = 0;
        counter = 0;
      }

      bool inLineOccurrence = false;
      for(int j = 0; j < Nano->tam; j++)
      {
        if(Nano->mat[i][j - 1] == 0 && Nano->mat[i][j] == 1 && j != 0 && inLineOccurrence == false)
        {
          for(int k = 0; k < Nano->regrasLin[i][0]; k++)
          {
            if(Nano->mat[i][j + k] == -1)
            {
              Nano->mat[i][j + k] = 1;
            }
          }
          inLineOccurrence = true;
        }
      }
    }
  }
}

void borderSquaresRC(Nanograma* Nano)
{
  //Preenche a última regra, caso esta esteja na borda final de uma coluna
  for(int i = 0; i < Nano->tam; i++)
  {
    int saver = 0;
    //Lê a última regra
    for(int j = 0; j < 4; j++)
    {
      if(Nano->regrasCol[i][j + 1] == 0)
      {
        saver = Nano->regrasCol[i][j];
        break;
      }
    }

    //Caso o asterisco esteja na borda
    if(Nano->mat[Nano->tam - 1][i] == 0)
    {
      //Indica onde começam os asteriscos
      int x = Nano->tam - saver;
      
      //Itera sobre todos os termos menos o último, evitando falha de segmentação em Nano->tam
      for(int j = 0; j < Nano->tam-1; j++)
      {
        //Caso o termo indice (Nanotam -1) - j e o que vier depois dele for 0, ou seja, procura pelo * .
        //independente de quanto pontos vierem depois
        if(Nano->mat[(Nano->tam - 1) - j][i] == 1 && Nano->mat[Nano->tam - j][i] == 0 )
        {
          //Itera sobre os lugares em que serão colocados os asteriscos
          for(int k = 0; k < saver; k++)
          {
            //Coloca o ponto antes da regra
            if(k == 0 && k + (x-2) >= 0)
            {
                if(Nano->mat[k + (x - 2)][i] == -1)
                {
                  Nano->mat[k + (x - 2)][i] = 0;
                }
            }
            //Preenche os asteriscos
            if(Nano->mat[k + (x - 1)][i] == -1)
            {
              Nano->mat[k + (x - 1)][i] = 1;
            }
          }
        }
      }
    }
    //Caso tenha pontos depois
    else if(Nano->mat[Nano->tam - 1][i] == 1)
    {
      //Indica o começo dos asteriscos
      int x = Nano->tam - saver;
      if(x > 0)
      {
        //Coloca o ponto, se houver espaço na matriz
        Nano->mat[x - 1][i] = 0;
      }
      //printf("flag test 1");
      for(int j = 0; j < saver; j++)
      {
        //Preenche os asteriscos
        if(Nano->mat[x+j][i] == -1)
        {
          Nano->mat[x + j][i] = 1;
          //printf("flag test 1.01\n");
        }
      }
    }
  }
}

void borderSquaresRL(Nanograma* Nano)
{
  //Daqui pra frente, mesma coisa só que pra linha
  //Preenche as linhas
  for(int i = 0; i < Nano->tam; i++)
  {
    int saver = 0;
    //Lê a última regra
    for(int j = 0; j < 4; j++)
    {
      if(Nano->regrasLin[i][j + 1] == 0)
      {
        saver = Nano->regrasLin[i][j];
        break;
      }
    }

    //Caso o asterisco esteja no final da linha
    if(Nano->mat[i][Nano->tam - 1] == 0)
    {
      int x = Nano->tam - saver;
      //printf(" este e o x = %d\n",x);
      for(int j = 0; j < Nano->tam - 1; j++)
      {
        if(Nano->mat[i][(Nano->tam - 1) - j] == 1 && Nano->mat[i][Nano->tam - j] == 0)
        {
          for(int k = 0; k < saver; k++)
          {
            if(k == 0 && k + (x-2) >= 0) // verificar
            {
                if(Nano->mat[i][k + (x - 2)] == -1)
                {
                  Nano->mat[i][k + (x - 2)] = 0;
                }
            }
            if(Nano->mat[i][k + (x - 1)] == -1)
            {
              Nano->mat[i][k + (x - 1)] = 1;
            }
          }
        }
      }
    }
    //Caso haja pontos depois do asterisco na linha
    else if(Nano->mat[i][Nano->tam - 1] == 1)
    {
      int x = Nano->tam - saver;
      if(x > 0)
      {
        Nano->mat[i][x - 1] = 0;
      }
      for(int j = 0; j < saver; j++)
      {
        if(Nano->mat[i][x+j] == -1)
        {
          //printf("esse e o x+j %d",x+j);// nunca chegou aqui
          Nano->mat[i][x + j] = 1;
        }
      }
    }
  }
  

}

void setSections(Nanograma *Nano)
{
  int section = 0;
  bool newSection;
//------------------------------------------------------------------------
  //Conta o número de seções nas colunas
  for(int i = 0; i < Nano->tam; i++)
  {
    newSection = true;
    for(int j = 0; j < Nano->tam; j++)
    {
      if(Nano->mat[j][i] == 0 && newSection == false)
      {
        newSection = true;
      }
      else if((Nano->mat[j][i] == 1 || Nano->mat[j][i] == -1) && newSection == true)
      {
        section++;
        newSection = false;
      }

      
    } 
      Nano->secoesTotais[i] = section;
      section = 0;
  }
//-------------------------------------------------------------------------------------------
  //Conta o número de seções nas linhas
  for(int j = 0; j < Nano->tam; j++)
  {
    newSection = true;
    for(int i = 0; i < Nano->tam; i++)
    {
      if(Nano->mat[j][i] == 0 && newSection == false)
      {
        newSection = true;
      }
      else if((Nano->mat[j][i] == 1 || Nano->mat[j][i] == -1) && newSection == true)
      {
        section++;
        newSection = false;
      }

    }
      Nano->secoesTotais[j + Nano->tam] = section;
      section = 0;
  }
//-------------------------------------------------------------------------------------
}

void closeSections(Nanograma* Nano)
{
  bool asterisk = false, change = false;
  //Fecha as colunas extras na seção
  for(int i = 0; i < Nano->tam; i++)
  {
    if(Nano->qtdRegras[0][i] == 1 && Nano->secoesTotais[i] > 1)
    {
      for(int j = 0; j < Nano->tam; j++)
      {
        if(Nano->mat[j][i] == 1)
        {
          asterisk = true;
        }
        else if(Nano->mat[j][i] == 0 && asterisk == true)
        {
          change = true;
        }
        else if(change == true && Nano->mat[j][i] == -1)
        {
          Nano->mat[j][i] = 0;
        }
      }
      asterisk = false;
      change = false;
      for(int j = (Nano->tam - 1); j >= 0; j--)
      {
        if(Nano->mat[j][i] == 1)
        {
          asterisk = true;
          continue;
        }
        else if(Nano->mat[j][i] == 0 && asterisk == true)
        {
          change = true;
          continue;
        }
        else if(change == true && Nano->mat[j][i] == -1)
        {
          Nano->mat[j][i] = 0;
        }
      }
      asterisk = false;
      change = false;
    }
  }

//-----------------------------------------------------------
  //Fecha as linhas extras na seção
  for(int j = 0; j < Nano->tam; j++)
  {
    if(Nano->qtdRegras[1][j] == 1 && Nano->secoesTotais[j + Nano->tam] > 1)
    {
      for(int i = 0; i < Nano->tam; i++)
      {
        if(Nano->mat[j][i] == 1)
        {
          asterisk = true;
          continue;
        }
        else if(Nano->mat[j][i] == 0 && asterisk == true)
        {
          change = true;
        }
        else if(change == true && Nano->mat[j][i] == -1)
        {
          Nano->mat[j][i] = 0;
        }
      }
      asterisk = false;
      change = false;
      for(int i = (Nano->tam - 1); i >= 0; i--)
      {
        if(Nano->mat[j][i] == 1)
        {
          asterisk = true;
          continue;
        }
        else if(Nano->mat[j][i] == 0 && asterisk == true)
        {
          change = true;
          continue;
        }
        else if(change == true && Nano->mat[j][i] == -1)
        {
          Nano->mat[j][i] = 0;
        }
      }
      asterisk = false;
      change = false;
    }
  }

}

void fillOnes(Nanograma* Nano)
{
  //Conta os espaços vazios nas colunas
  int emptySpaces = 0, asterisks = 0;
  for(int i = 0; i < Nano->tam; i++)
  {
    for(int j = 0; j < Nano->tam; j++)
    {
      if(Nano->mat[j][i] == -1)
      {
        emptySpaces++;
      }
      else if(Nano->mat[j][i] == 1)
      {
        asterisks++;
      }
    }
    int checker[2];
    CountLC(Nano, 'c', i, checker);
    if(emptySpaces == (checker[0] - asterisks))
    {
      for(int j = 0; j < Nano->tam; j++)
      {
        if(Nano->mat[j][i] == -1)
        {
          Nano->mat[j][i] = 1; 
        }
      }
    }
    emptySpaces = 0;
    asterisks = 0;
    checker[0] = 0;
    checker[1] = 0;
  }

 // for para linha
  for(int j = 0; j < Nano->tam; j++)
  {
    for(int i = 0; i < Nano->tam; i++)
    {
      if(Nano->mat[j][i] == -1)
      {
        emptySpaces++;
      }
      else if(Nano->mat[j][i] == 1)
      {
        asterisks++;
      }
    }
    int checker[2];
    CountLC(Nano, 'l', j, checker);

    if(emptySpaces == (checker[0] - asterisks))
    {
      for(int i = 0; i < Nano->tam; i++)
      {
        if(Nano->mat[j][i] == -1)
        {
          Nano->mat[j][i] = 1; 
        }
      }
    }
    emptySpaces = 0;
    asterisks = 0;
    checker[0] = 0;
    checker[1] = 0;
  }
}

void compareVet(Nanograma* Nano)
{

}


// versao antiga
/*
void iterativeParteun(Nanograma *nano)
{
  int** mat_aux = malloc (nano->tam * sizeof(int*));

  for (int i = 0 ; i < nano->tam; i++ )
  {
    mat_aux[i] = malloc (sizeof(int));
  }

  for(int i = 0 ; i < nano->tam; i++)
  {
    for (int j = 0 ; j < nano->tam; j++)
    {
       mat_aux[i][j]=nano->mat[i][j];
    }
  
  }

  int receba = calc_iterations(nano);



  for (int i = 0; i < receba; i++) 
  {      
    for (int r = 0; r < nano->tam; r++) 
    {
      for (int c = 0; c < nano->tam; c++) 
      {
        mat_aux[r][c] = nano->mat[r][c];
      }
    }
    int bitIndex = 0;
    for (int r = 0; r < nano->tam; r++) 
    {
      for (int c = 0; c < nano->tam; c++) 
      {
        if (mat_aux[r][c] == -1) 
        {
          // coloca 0 ou 1 baseado na iteracao
          if (i & (1 << bitIndex)) 
          {
            mat_aux[r][c] = 1;
          } 
          else 
          {
            mat_aux[r][c] = 0;
          }
          bitIndex++;
        }
      }
    }
      if((validadaIterationCol(nano,mat_aux) == true) && (validadaIterationLin(nano,mat_aux) == true)){
          printMatrixIteration(nano,mat_aux);
          nano->solution++;
      }
  
  }
  
  for (int i = 0 ; i < nano->tam; i++)
  {
    free(mat_aux[i]);
  }
  free(mat_aux);

}
*/
int calc_iterations(Nanograma *nano)
{
  int contadorDeMenosUm = 0;
    // identificando aonde na matriz tem -1;
    for (int i = 0; i< nano->tam; i++)
    {
      for (int j = 0; j< nano->tam; j++) 
      {
          if (nano->mat[i][j]==-1)
            contadorDeMenosUm++;
      }
    }
    int totalIterations = pow (2,contadorDeMenosUm);
    return totalIterations;
}

void printMatrixIteration(Nanograma *nano, int **mat_aux)
{
    for(int i = 0; i < nano->tam; i++){
      for(int j = 0; j < nano->tam; j++)
      {
          if(mat_aux[i][j] == 1)
            printf("* ");
          else{ 
              if (mat_aux[i][j] == 0){
                  printf(". ");
                }
              }
      }
      printf("\n");
    
    }

  printf("\n");

}


void checkCompletionC(Nanograma* Nano)
{
  bool gap;
  for(int i = 0; i < Nano->tam; i++)
  {
    gap = false;
    for(int j = 0; j < Nano->tam; j++)
    {
      if(Nano->mat[j][i] == -1)
      {
        gap = true;
        break;
      }
    }
    if(gap == false)
    {
      Nano->regrasCol[i][5] = 2;
    }
  }
}

void checkCompletionL(Nanograma* Nano)
{
  bool gap;
  for(int i = 0; i < Nano->tam; i++)
  {
    gap = false;
    for(int j = 0; j < Nano->tam; j++)
    {
      if(Nano->mat[i][j] == -1)
      {
        gap = true;
        break;
      }
    }
    if(gap == false)
    {
      Nano->regrasLin[i][5] = 2;
    }
  }
}

bool validadaIterationLin(Nanograma *nano, int **mat_aux)
{   // for inicial to parse throught regras lin mat regra por regra
    for(int y = 0; y<nano->tam; y++){
      //int m_counter =0;
      //int contador =0;
      //int hold_position_after_astr_seguido =0;
      for(int yy = 0; yy<5; yy++){
        //int m = nano->regrasLin[y][yy]; // regra fica sendo m
        int total_ast_lin = 0;
        //int astr_seguido =0;
        int total_regra_ast =0;

       
        
        for (int tot = 0; tot<nano->tam; tot++){
          if (mat_aux[y][tot] == 1)
            total_ast_lin++;
          }
        
        for (int pp = 0; pp<5; pp++){
          if(nano->regrasLin[y][pp] > 0)
            {
              total_regra_ast+= nano->regrasLin[y][pp];
            }
        }
        
        if (total_regra_ast!=total_ast_lin)
          return false;
        

         //printf("este e o M %d\n",m);
        

        
        
 
        //m_counter++;
/*
        for (int mama = hold_position_after_astr_seguido; mama < nano->tam; mama++)
          {
              if (mat_aux[y][mama]==1){
                  for(;;){
                    if(mat_aux[y][mama+astr_seguido]!=1 || (mama+astr_seguido>=nano->tam-1)){
                        hold_position_after_astr_seguido = mama+astr_seguido;
                        break;
                    }
                    astr_seguido++;
                  }
                  break;
              }
          }
          if ((astr_seguido!=m )&&m>0)
             return false;

            
          }
          */

          /*
          else{
            if ((m == 0) && (m_counter!=0)){
              for (int cansei = 0; cansei < nano->tam; cansei++){
                if (mat_aux[y][cansei] == 1){
                  printMatrixIteration(nano,mat_aux);
                  return false;
                }
              }
            }
          }
          */

          //m_counter++;
      }

      
    
 // se nao ha mais asteriscos na linha que na regra
 // se nao ha mais ou menos asteriscos seguidos como especificado na regra


    }

    for (int i = 0; i < nano->tam; i++)
    {
      // se regra for 0 e houver qualquer 1 reotrne a iteracao como false
      if (nano->regrasLin[i][0]==0){
        for (int j = 0; j< nano->tam; j++){
          if( mat_aux[i][j] != 0)
            return false;
        }
      }
      else
      {
        //Itera sobre todas as linhas
        //Contador que divide os grupos de asteriscos
        bool startCounter = false;
        //contador de asteriscos, vetor que será comparado ao regrasLin e um index para salvar os valores
        int counter = 0, index = 0, values[5];

        for(int j = 0; j < 5; j++)
        {
          values[j] = 0;
        }

        //Itera sobre cada termo da coluna i
        for(int k = 0; k < nano->tam; k++)
        {
          //Se o termo for . e o contador já tiver sido iniciado, fecha a contagem anterior e começa uma nova
          if(mat_aux[i][k] == 0 && startCounter == true)
          {
            startCounter = false;
            values[index] = counter;
            index++;
            counter = 0;
          }

          //Se o termo for um ponto, abre uma contagem(caso não esteja aberta) e conta o número de *
          if(mat_aux[i][k] == 1)
          {
            if(startCounter == false)
            {
              startCounter = true;
            }
            counter++;
          }

        }

        if(counter != 0)
        {
          for(int j = 0; j < 5; j++)
            {
              if(values[j] == 0)
              {
                values[j] = counter;
                break;
              }
            }
        }
        
        for(int j = 0; j < 5; j++)
        {
          if(values[j] != nano->regrasLin[i][j])
          {
            return false;
          }
        }
    }

      
      
    }
    
  //printMatrixIteration(nano,mat_aux);
  return true;
  }

bool validadaIterationCol(Nanograma* Nano, int**mat_aux)
{
  //Versão final
  for(int i = 0; i < Nano->tam; i++)
  {
    if(Nano->regrasCol[i][0] == 0)
    {
      for(int j = 0; j < Nano->tam; j++)
      {
        if(mat_aux[j][i] != 0)
        {
          return false;
        }
      }
    }
    else
    {
        //Itera sobre todas as colunas
        //Contador que divide os grupos de asteriscos
        bool startCounter = false;
        //contador de asteriscos, vetor que será comparado ao regrasCol e um index para salvar os valores
        int counter = 0, index = 0, values[5];

        for(int j = 0; j < 5; j++)
        {
          values[j] = 0;
        }

        //Itera sobre cada termo da coluna i
        for(int k = 0; k < Nano->tam; k++)
        {
          //Se o termo for . e o contador já tiver sido iniciado, fecha a contagem anterior e começa uma nova
          if(mat_aux[k][i] == 0 && startCounter == true)
          {
            startCounter = false;
            values[index] = counter;
            index++;
            counter = 0;
          }

          //Se o termo for um ponto, abre uma contagem(caso não esteja aberta) e conta o número de *
          if(mat_aux[k][i] == 1)
          {
            if(startCounter == false)
            {
              startCounter = true;
            }
            counter++;
          }

        }

        if(counter != 0)
        {
          for(int j = 0; j < 5; j++)
            {
              if(values[j] == 0)
              {
                values[j] = counter;
                break;
              }
            }
        }
        
        for(int j = 0; j < 5; j++)
        {
          if(values[j] != Nano->regrasCol[i][j])
          {
            return false;
          }
        }
    }
  }
  //printMatrixIteration(Nano,mat_aux);
  //printf("Chegou um verdadeiro\n");
  return true;
} 


// funcao para  comparara as duas matrimatrises  element a elemento e se algum elemento for diferente entao retorna  falso entao a matrix e validada como nova solucao e guardada na lista
bool matrixSaoIguais(int **mat1, int **mat2, int tam) {
    for (int i= 0;i< tam;i++) {
        //printf("entrou aqui\n");
        for (int j= 0;j< tam;j++) {
            // printf("falah de segmentacao nao estava aqui\n");
            if (mat1[i][j] != mat2[i][j]) 
            {
                return false;
            }
        }
    }
    return true; // caso cehgou aqui matrizes sao iguais testado e pelo visto working as intended
}

// armazena e compara se iguais ou diff
// matriz de matrizes guardando uma lista de matrizaes q raiva
bool soyElFuego(int ***solutions, int num_solutions, int **new_mat, int tamanho) {
    // usa de listas para armazenar respostas
    for (int i = 0; i < num_solutions; i++) {
        if (matrixSaoIguais(solutions[i], new_mat, tamanho)) {
            return false;  // mat esta na lista entao nao prescisa adicionar ela
        }
    }
    return true; // adiciona
}

// copia a matrix
void copy_matrix(int **A, int **B, int x) {
    for (int i= 0;i < x;i++) {
        for (int j= 0;j < x;j++) {
            B[i][j] = A[i][j];
        }
    }
}

// versao atualizada  que resolve o problema de imprimir a mesma permutacao resolvida pois armazena agr as matrizes
void iterativeParteun(Nanograma *nano) { 
    
    // receita de bolo
    int **mat_aux = malloc(nano->tam * sizeof(int*));
    for (int i = 0; i < nano->tam; i++) {
        mat_aux[i] = malloc(nano->tam * sizeof(int));
    }

    // manter qtd de sol
    //int ***solutions = malloc(0);  // inicializa com 0
    //int num_solutions = 0;

    int receba = calc_iterations(nano); // verificado

    // qtd iteracoes
    for (int i = 0; i < receba; i++) {
        
        // copia da mat original para a mat auxiliar aonde o -1 permuta
        for (int r = 0; r < nano->tam; r++) {
            for (int c = 0; c < nano->tam; c++) {
                mat_aux[r][c] = nano->mat[r][c];
            }
        }
        // funciona
        // enche com base nas permutas
        int bitIndex = 0;
        for (int r = 0; r < nano->tam; r++) {
            for (int c = 0; c < nano->tam; c++) {
                if (mat_aux[r][c] == -1) {
                  // shift de 1 para a esquerda
                  // if bitIndex = 0, entao 1 << 0 resulta em in 0001 (binario para 1).
                  //if bitIndex = 2, entao 1 << 2 res in 0100 (binario para 4). e assin susetivametne
                  // para qualquer,bitIndex, essa operation cria um numero binario acom um  1 in na posisao do index e os 0s em outros lugares.
                  // o operador & and bitwise faz de forma similar o que o && normal faz se ambos. nesse caso compara os bits de 2 nums e muda o bit resultante para 1 se ambos forem 1 else 0 
                  
                  //se i = 0101 (binario  5) e 1 << bitIndex = 0100 (binario  4), 
                  //a operacao bitwise  (and) i & (1 << 2) resulta em 0100 (bin 4), pois ambos numeros tem q na 3 posicao

                   //a  regra i & (1 << bitIndex) checa se o  bitIndexzimo bit no bit index i esta setado em  1.
                  //if  bitIndexzimo bit == 1, result valor nao 0, e a condicao avalia como true.
                  //if  bitIndexzimo bit == 0,  result em 0,  avalia para false.

                    
                    
                    if (i & (1 << bitIndex)) { // i & (1 << bitIndex) checka se o bitIndex bit de i esta em 1 (using bitwise operations). se verdade, o elemento vai para 1; else 0.

                        mat_aux[r][c] = 1;
                    } else {
                        mat_aux[r][c] = 0;
                    }
                    bitIndex++;
                }
            }
        }

        // checa if configuracao atual e valida por ambs linhas e colunas
        if ((validadaIterationCol(nano, mat_aux) == true) && (validadaIterationLin(nano, mat_aux) == true)) {
            
            if (soyElFuego(nano->solutions, nano->num_solutions, mat_aux, nano->tam) == true) {
                // Allocate memory for the new solution and copy the matrix
                
                nano->solutions = realloc(nano->solutions, (nano->num_solutions + 1) * sizeof(int**)); // realoca de 0 o espaco +1 como e inicializado com 0 dps incrementa embaixo
                
                nano->solutions[nano->num_solutions] = malloc(nano->tam * sizeof(int*));
                
                
                for (int i = 0; i < nano->tam; i++){
                    nano->solutions[nano->num_solutions][i] = malloc(nano->tam * sizeof(int)); // testar se a fallha esta aqui
                }

                copy_matrix(mat_aux, nano->solutions[nano->num_solutions], nano->tam);


                printf("SOLUTION %d:\n",(nano->solution + 1));

                printMatrixIteration(nano, mat_aux);
                nano->solution++;

                // incrementa qtd de sol
                nano->num_solutions++;
            }
            else {
              //printf("mat descartada por ser msm sol\n");
              printf("\a"); 
            }
        }
    }

    // Clibera a memoria
    

    for (int i = 0; i < nano->tam; i++) {
        free(mat_aux[i]);
    }
    free(mat_aux);
}



void storeCombinations(int* groups, int groupSize, int sum, int index, int currentSum) 
{
    if (currentSum > sum || resultCount >= MAX_COMBINATIONS) 
    {
        return; // Exceeded the target sum or storage limit
    }

    if (index == groupSize) 
    {
        if (currentSum == sum) 
        {
            // Store the valid combination in the results array
            for (int i = 0; i < groupSize; i++) {
                results[resultCount][i] = groups[i];
            }
            resultCount++;
        }
        return;
    }

    // Try all non-negative values for the current group element
    for (int i = 0; i <= sum; i++) 
    {
        groups[index] = i;
        storeCombinations(groups, groupSize, sum, index + 1, currentSum + i);
    }
}

// Wrapper function to initiate the process
void calculateCombinations(int groupSize, int sum) 
{
    int* groups = (int*)malloc(groupSize * sizeof(int));
    if (groups == NULL) 
    {
        printf("Memory allocation error!\n");
        return;
    }

    // Store all valid combinations
    storeCombinations(groups, groupSize, sum, 0, 0);

    free(groups);
}

void resetResults() 
{
    for (int i = 0; i < resultCount; i++) 
    {
        for (int j = 0; j < 100; j++) 
        {
            results[i][j] = 0;
        }
    }
    resultCount = 0; // Reset the count of stored combinations
}

void possibilities(Nanograma *Nano)
{
  int* base = malloc(Nano->tam * sizeof(int));
  int* tests = malloc(Nano->tam * sizeof(int));

  for(int i = 0; i < Nano->tam; i++)
  {
    if(Nano->qtdRegras[0][i] == 1)
    {
      //continue;
    }
    //Pula a coluna caso já esteja completa
    if(Nano->regrasCol[i][5] == 2)
    {
      //continue;
    }

    //Copia a coluna original
    //printf("Base da coluna %d:\n", i);
    for(int j = 0; j < Nano->tam; j++)
    {
      base[j] = Nano->mat[j][i];
      //printf("%d ", base[j]);
    }
    //printf("\n");

    int sum = 0;
    int groupSize = 0;
    if(Nano->qtdRegras[0][i] > 1)
    {
    //Vetor que armazena o número de asteriscos e pontos que o vetor deve conter no final
    int summary[2];
    summary[0] = 0;
    summary[1] = 0;
    CountLC(Nano, 'c', i, summary);

    //a soma do número de pontos deve ser igual a sum, dividido entre seções separadas por asteriscos
    sum = 0;
    sum = summary[1] - abs((Nano->qtdRegras[0][i] - 1));

    //O número de grupos corresponde a regras+1
    groupSize = Nano->qtdRegras[0][i] + 1;
   
    //Calcula todas as combinações de pontos
    
    }
    else // especificar quando 0
    {
      groupSize = 2;
      sum = Nano->tam - Nano->regrasCol[i][0];
    }
    resetResults();
    calculateCombinations(groupSize, sum);

    //Aloca o vetor das comparaçoes
    int** trues = malloc(resultCount * sizeof(int*));

    for(int k = 0; k < resultCount; k++)
    {
      trues[k] = malloc(Nano->tam * sizeof(int));
    }

    for(int k = 0; k < resultCount; k++)
    {
      for(int l = 0; l < Nano->tam; l++)
      {
        trues[k][l] = -2;
      }
    }
    //--------------------------------------------------------------
    //Itera sobre todas as combinações
    int valid = 0;
    for(int k = 0; k < resultCount; k++)
    {
      
      int terms = 0;
      int counter = 0;
      int counter2 = 0;
      
      //Monta a possibilidade da coluna
      for(int j = 0; j < groupSize + Nano->qtdRegras[0][i]; j++)
      {
        if(j % 2 == 0)
        {//roda os pontos //* * . * .
          
          for(int l = 0; l < results[k][counter]; l++)
          {
            tests[terms] = 0;
            terms++;
          }
          counter++;

        }
        else
        {//roda os asteriscos
          for(int l = 0; l < Nano->regrasCol[i][counter2]; l++)
          {
            tests[terms] = 1;
            terms++;
          }
          if(j != ((groupSize + Nano->qtdRegras[0][i]) - 2))
          {
            tests[terms] = 0;
            terms++;
          }
          counter2++;

        }
        //printf("\n\nNumber of iterations: %d\n", j+1);
        //printf("results[k][counter] = %d\n", results[k][counter]);
        //printf("Chegou aq: valor de counter agora: %d terms: %d\n", counter, terms);
        
        //.. * * . . * * .
      
      }
      //printf("\n");
      for(int l = 0; l < Nano->tam; l++)
      {
        //printf("%d ", tests[l]);
      }
      //printf("\n");

      bool approved = true;
      
      for(int l = 0; l < Nano->tam; l++)
      {
        if(tests[l] != base[l] && base[l] != -1)
        {
          approved = false;
        }
      }
      
      if(approved == true)
      {
        for(int l = 0; l < Nano->tam; l++)
        {
           trues[valid][l] = tests[l];
        }
        valid++;
      }
    }

    //
    //printf("Contidos no trues:\n");
    for(int k = 0; k < valid; k++)
    {
      for(int l = 0; l < Nano->tam; l++)
      {
        //printf("%d ", trues[k][l]);
      }
      //printf("\n");
    }

    bool invalidCollum = false;
    //printf("Number of valid collums = %d\n", valid);
    if(valid == 1)
    {
      for(int k = 0; k < Nano->tam; k++)
      {
        base[k] = trues[0][k];
      }
    }
    else
    {
      /*trues
      {
        1 1 0 0 1
        0 1 1 0 1
        F V F V V
      }
      */
     for(int k = 0; k < Nano->tam; k++)
      {
        invalidCollum = false;
        //int index = 0;
        for(int l = 1; l < valid; l++)
        {
          if(trues[0][k] != trues[l][k])
          {
            invalidCollum = true;
          }
          
        }
        if(invalidCollum == false)
        {
          base[k] = trues[0][k];
        }
      }
    }
    /*
    
    
    1 1 0 0 1 
    0 1 1 0 1 
    resultado.

    verificacao da qtd de contidos nos trues ou linhas da mat ocupadas
    dps
    comparar todos os valores das colunas 
    indice por indice
    in indice where all values == entao nano.mat [indice iguais][i]  mudar d
    
    */
    //printf("Resultado da coluna:\n");
    for(int k = 0; k < Nano->tam; k++)
    {
      //printf("%d ", base[k]);
    }
    //printf("\n");

    for(int j = 0; j < Nano->tam; j++)
    {
      Nano->mat[j][i] = base[j];
    }
    for(int k = 0; k < resultCount; k++)
    {
      free(trues[k]);
    }
    free(trues);

  }

  free(tests);
  free(base);
}

void possibilitiesL(Nanograma *Nano)
{
  int* base = malloc(Nano->tam * sizeof(int));
  int* tests = malloc(Nano->tam * sizeof(int));

  for(int i = 0; i < Nano->tam; i++)
  {
    if(Nano->qtdRegras[i][0] == 1)
    {
      //continue;
    }
    //Pula a coluna caso já esteja completa
    if(Nano->regrasLin[i][5] == 2)
    {
      //continue;
    }

    //Copia a coluna original
    printf("Base da coluna %d:\n", i);
    for(int j = 0; j < Nano->tam; j++)
    {
      base[j] = Nano->mat[i][j];
      printf("%d ", base[j]);
    }
    printf("\n");

    int sum = 0;
    int groupSize = 0;
    if(Nano->qtdRegras[1][i] > 1)
    {
    //Vetor que armazena o número de asteriscos e pontos que o vetor deve conter no final
    int summary[2];
    summary[0] = 0;
    summary[1] = 0;
    CountLC(Nano, 'l', i, summary);

    //a soma do número de pontos deve ser igual a sum, dividido entre seções separadas por asteriscos
    sum = 0;
    sum = summary[1] - abs((Nano->qtdRegras[1][i] - 1));

    //O número de grupos corresponde a regras+1
    groupSize = Nano->qtdRegras[1][i] + 1;
   
    //Calcula todas as combinações de pontos
    
    }
    else // especificar quando 0
    {
      groupSize = 2;
      sum = Nano->tam - Nano->regrasLin[i][0];
    }
    resetResults();
    calculateCombinations(groupSize, sum);

    //Aloca o vetor das comparaçoes
    int** trues = malloc(resultCount * sizeof(int*));

    for(int k = 0; k < resultCount; k++)
    {
      trues[k] = malloc(Nano->tam * sizeof(int));
    }

    for(int k = 0; k < resultCount; k++)
    {
      for(int l = 0; l < Nano->tam; l++)
      {
        trues[k][l] = -2;
      }
    }
    //--------------------------------------------------------------
    //Itera sobre todas as combinações
    int valid = 0;
    for(int k = 0; k < resultCount; k++)
    {
      
      int terms = 0;
      int counter = 0;
      int counter2 = 0;
      
      //Monta a possibilidade da coluna
      for(int j = 0; j < groupSize + Nano->qtdRegras[1][i]; j++)
      {
        if(j % 2 == 0)
        {//roda os pontos //* * . * .
          
          for(int l = 0; l < results[k][counter]; l++)
          {
            tests[terms] = 0;
            terms++;
          }
          counter++;

        }
        else
        {//roda os asteriscos
          for(int l = 0; l < Nano->regrasLin[i][counter2]; l++)
          {
            tests[terms] = 1;
            terms++;
          }
          if(j != ((groupSize + Nano->qtdRegras[1][i]) - 2))
          {
            tests[terms] = 0;
            terms++;
          }
          counter2++;

        }
        //printf("\n\nNumber of iterations: %d\n", j+1);
        //printf("results[k][counter] = %d\n", results[k][counter]);
        //printf("Chegou aq: valor de counter agora: %d terms: %d\n", counter, terms);
        
        //.. * * . . * * .
      
      }
      printf("\n");
      for(int l = 0; l < Nano->tam; l++)
      {
        printf("%d ", tests[l]);
      }
      printf("\n");

      bool approved = true;
      
      for(int l = 0; l < Nano->tam; l++)
      {
        if(tests[l] != base[l] && base[l] != -1)
        {
          approved = false;
        }
      }
      
      if(approved == true)
      {
        for(int l = 0; l < Nano->tam; l++)
        {
           trues[valid][l] = tests[l];
        }
        valid++;
      }
    }

    //
   printf("Contidos no trues:\n");
    for(int k = 0; k < valid; k++)
    {
     for(int l = 0; l < Nano->tam; l++)
      {
        printf("%d ", trues[k][l]);
      }
      printf("\n");
    }

    bool invalidLin = false;
    printf("Number of valid collums = %d\n", valid);
    if(valid == 1)
    {
      for(int k = 0; k < Nano->tam; k++)
      {
        base[k] = trues[0][k];
      }
    }
    else
    {
      /*trues
      {
        1 1 0 0 1
        0 1 1 0 1
        F V F V V
      }
      */
     for(int k = 0; k < Nano->tam; k++)
      {
        invalidLin = false;
        //int index = 0;
        for(int l = 1; l < valid; l++)
        {
          if(trues[0][k] != trues[l][k])
          {
            invalidLin = true;
          }
          
        }
        if(invalidLin == false)
        {
          base[k] = trues[0][k];
        }
      }
    }
    /*
    
    
    1 1 0 0 1 
    0 1 1 0 1 
    resultado.

    verificacao da qtd de contidos nos trues ou linhas da mat ocupadas
    dps
    comparar todos os valores das colunas 
    indice por indice
    in indice where all values == entao nano.mat [indice iguais][i]  mudar d
    
    */
    printf("Resultado da coluna:\n");
    for(int k = 0; k < Nano->tam; k++)
    {
      printf("%d ", base[k]);
    }
    printf("\n");

    for(int j = 0; j < Nano->tam; j++)
    {
      Nano->mat[i][j] = base[j];
    }
    for(int k = 0; k < resultCount; k++)
    {
      free(trues[k]);
    }
    free(trues);

  }

  free(tests);
  free(base);
}



bool checkFinish(Nanograma* Nano)
{
  for(int i = 0; i < Nano->tam; i++)
  {
    for(int j = 0; j < Nano->tam; j++)
    {
      if(Nano->mat[i][j] == -1)
      {
        return false;
      }
    }
  }
  return true;
}









