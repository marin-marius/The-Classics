#include<stdio.h>
#include<stdlib.h>

#define MAX_GAME_VALUE 9
#define MIN_GAME_VALUE 0
#define MIN_LINE_NUMBER 1
#define MIN_COLUMN_NUMBER 1
#define MAX_LINE_NUMBER 1000
#define MAX_COLUMN_NUMBER 500


void task2();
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
    aux = matrix[0][*c];
    for(int rot=0;rot<N-1;rot++)
    {
      matrix[rot][*c] = matrix[rot+1][*c];
    }
    matrix[N-1][*c]=aux;
  } 
  return 0;
}

void display_matrix(int N, int M, int **matrix)
{
  for(int i=0;i<N;i++)
  {
    for(int j=0;j<M;j++)
      printf("%d", matrix[i][j]);
    printf("\n");
  }
}

int main(void)
{
  int task_number;
  printf("Task number: ");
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
      break;
    }
    case 2:
      task2();
      break;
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
  display_matrix(N, M, matrix);
  free_matrix(N, matrix);
  return 0;
}
