#include<stdio.h>
#include<stdlib.h>

void read_matrix();
void task1();
void task2();
void task3();
void task4();
void task5();

int main(void)
{
  int task_number;
  printf("Task number: ");
  scanf("%d", &task_number);
  if(task_number < 1 || task_number > 5)
  {
    fprintf(stderr, "Invalid task number.");
    return 1;
  }
  read_matrix();
  switch(task_number)
  {
    case 1:
      task1();
      break;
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
  return 0;
}
