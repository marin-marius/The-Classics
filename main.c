#include<stdio.h>
#include<stdlib.h>

#define MAX_GAME_VALUE 9
#define MIN_GAME_VALUE 0
#define MIN_LINE_NUMBER 1
#define MIN_COLUMN_NUMBER 1
#define MAX_LINE_NUMBER 1000
#define MAX_COLUMN_NUMBER 500
#define START_CADRAN 0
#define END_CADRAN 2

#define SCOR_DIAGONALA 7
#define SCOR_X 21



//pe o linie se afla macar 3 simboluri identice
int combinatie_linie(int M, int **matrix, int linie, int *lungime_max, int *element_lungime_max)
{
  //scorul asociat este lungime_max, daca mai >=3
  // trebuie sa ies cu lungimea maxima a unei secvente si ce element anume apare
  int lungime = 1, element = matrix[linie][0];
  *lungime_max = 1; *element_lungime_max = element;

  for(int i=1;i<M;i++) //parcurg o linie
  {
    if(matrix[linie][i]==element)
      lungime++;
    else
    {
      if(lungime > *lungime_max)
      {
        *lungime_max=lungime;
        *element_lungime_max=element;
      }
      lungime=1;
      element=matrix[linie][i];
    }
  }

  if(lungime > *lungime_max)
  {
    *lungime_max=lungime;
    *element_lungime_max=element;
  }
  return 0;
}



void combinatie_diagonale(int **matrix, int nr_x, int *element_triplet_principal, int *element_triplet_secundar)
{
  *element_triplet_principal=-1;
  *element_triplet_secundar=-1;
  if(matrix[0][nr_x]==matrix[1][nr_x+1] && matrix[1][nr_x+1]==matrix[2][nr_x+2])
  {
    //diag principala
    *element_triplet_principal=matrix[0][nr_x];
  }
  if(matrix[0][nr_x+2]==matrix[1][nr_x+1] && matrix[1][nr_x+1]==matrix[2][nr_x])
  {
    //diag secund
    *element_triplet_secundar=matrix[0][nr_x+2];
  }
}

int scor_cadran(int N, int M, int **matrix)
{
  int fr[10]={0}, unique=0;
  for(int i=START_CADRAN;i<=END_CADRAN &&i<N;i++)
    for(int j=0;j<M;j++)
      fr[matrix[i][j]]++;
  for(int i=0;i<=9;i++)
    if(fr[i]!=0) unique++;
  if(unique<=2)
    return 100;
  if(unique<=4)
      return 15;
  return 0;
}


void task2(int N, int M, int **matrix, int *nr_combinatii_castigatoare, int *scor)
{
  *nr_combinatii_castigatoare=0;
  *scor=scor_cadran(N, M, matrix);
  int element_combinatie_linie, element_combinatie_principala, element_combinatie_secundara;
  int lungime;
  if(N>=3)
  {
    for(int i=0;i<M-2;i++)
    {
      combinatie_diagonale(matrix, i, &element_combinatie_principala, &element_combinatie_secundara);
      if(element_combinatie_principala!=-1 && element_combinatie_principala == element_combinatie_secundara)
      {
        //X castigator
        (*scor)+=SCOR_X;
        if(element_combinatie_principala==7)
          (*scor)+=SCOR_X; //dublu
        (*nr_combinatii_castigatoare)++;  
      }
      else
      {
        //i check diagonals separately
        if(element_combinatie_principala!=-1)
        {
          (*scor)+=SCOR_DIAGONALA;
          if(element_combinatie_principala==7)
            (*scor)+=SCOR_DIAGONALA;
          (*nr_combinatii_castigatoare)++;
        }
        if(element_combinatie_secundara!=-1)
        {
          (*scor)+=SCOR_DIAGONALA;
          if(element_combinatie_secundara==7)
            (*scor)+=SCOR_DIAGONALA;
          (*nr_combinatii_castigatoare)++;
        }
      }
    }
  }
  
  for(int i=START_CADRAN; i<=END_CADRAN&&i<N;i++)
  {
    combinatie_linie(M,matrix,i, &lungime, &element_combinatie_linie);
    if(lungime>=3)
    {
      (*nr_combinatii_castigatoare)++;
      (*scor) += lungime;
      if (element_combinatie_linie==7)
        (*scor)+=lungime; //dublu
    }
  }
}

void task3();
void task4();
void task5();

int **read_matrix(int *N, int *M)
{
  // Will return a matrix and its dimensions through the parameters. If anything fails, it returns NULL.
  if(N==NULL || M==NULL) return NULL; //Fail if the pointers are bad.
  if(scanf("%d", N) != 1 || *N < MIN_LINE_NUMBER || *N > MAX_LINE_NUMBER ) return NULL; // Reads the number of lines. If it fails to read or it doesn't fit constraints, abort.
  if(scanf("%d", M) != 1 || *M < MIN_COLUMN_NUMBER || *M > MAX_COLUMN_NUMBER) return NULL; // Reads the number of columns. If it fails to read or it  doesn't fit constraints, abort.

  int **matrix = malloc((*N) * sizeof(int *)); //Allocates the memory for an array of pointers, one pointer for each line.
  if(matrix==NULL) //If the allocation above fails...
    return NULL; //Return NULL.
    
  for(int i=0;i<*N;i++) //If the allocation doesn't fail, we iterate through the array of pointers, representing rows...
  {
    matrix[i] = malloc((*M) * sizeof(int)); //...allocating for each row as many integers as there are columns.
    if(matrix[i]==NULL)  //If any row fails to allocate...
    {
        for(int k=0;k<i;k++) //...go through every row we've allocated so far...
          free(matrix[k]); //...and free it...
      free(matrix); //...then the whole matrix.
      return NULL;
    }
  }
  
  //Reaching this point means we have all the memory allocated.
  for(int i=0;i<*N;i++) //Go through all the lines.
  {
    for(int j=0;j<*M;j++) //Go through every element of line i.
    {
      if(scanf("%d", &matrix[i][j])!=1 || matrix[i][j]<MIN_GAME_VALUE || matrix[i][j]>MAX_GAME_VALUE) //Read the (i,j)th element. 
      {
        //If that fails (failure to read or the input is not between the MIN and MAX values for the game)
        for(int k=0;k<*N;k++) //Go through every line allocated before...
        {
          free(matrix[k]); //...and free it...
        }
        free(matrix); //..and then the whole matrix...
        return NULL; //...and return NULL.
      }
    }
  }
  //If all is good, return the matrix. 
  return matrix;
}

void free_matrix(int N, int **matrix)
{
  for(int i = 0; i < N; i++)
  {
    free(matrix[i]);
  }
  free(matrix);
}

int task1(int *c, unsigned long long *r, int N, int M, int **matrix)
{
  if(scanf("%d", c) != 1 || *c < MIN_COLUMN_NUMBER - 1 || *c >= M) return 1;
  if(scanf("%llu", r) != 1) return 1;
  unsigned modulo_rotation_number = *r % (unsigned long long)N;
  int aux;
  for(int i = 0; i<modulo_rotation_number;i++)
  {
    aux = matrix[N-1][*c];
    for(int rot=N-1;rot>0;rot--)
    {
      matrix[rot][*c] = matrix[rot-1][*c];
    }
    matrix[0][*c]=aux;
  } 
  return 0;
}

void display_matrix(int N, int M, int **matrix)
{
  for(int i=0;i<N;i++)
  {
    for(int j=0;j<M;j++)
      printf("%d ", matrix[i][j]);
    printf("\n");
  }
}

int main(void)
{
  int task_number;
  if(scanf("%d", &task_number) != 1 || task_number < 1 || task_number > 5)
  {
    fprintf(stderr, "Invalid task number.");
    return 1;
  }


  int N, M, **matrix;
  matrix = read_matrix(&N, &M);
  if(matrix == NULL)
  {
    fprintf(stderr, "Problem allocating matrix.");
    return 1;
  }
  switch(task_number)
  {
    case 1:
    {
      int c;
      unsigned long long r;
      task1(&c, &r, N, M, matrix);
      display_matrix(N, M, matrix);
      break;
    }
    case 2:
    { 
      int nr_combinatii, scor;
      task2(N,M,matrix, &nr_combinatii, &scor);
      printf("%d\n%d\n", nr_combinatii, scor);
      break;
    }
    case 3:
      task3();
      break;
    case 4:
      task4();
      break;
    case 5:
      task5();
      break;
  };
  free_matrix(N, matrix);
  return 0;
}
