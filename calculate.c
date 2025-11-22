#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "calc.h"
int* calculate_arr(char** elements, int n_elements) \\Принимает на вход массив строк из чисел и операций и их кол-во
{
    if (n_elements % 3 != 0)
    {
        printf("Error, counts of elements should be % 3 == 0");
        exit(1);
    }
    int n_operations = n_elements / 3;
    int* res_arr = (int*)malloc(n_operations * sizeof(int));
    if (!res_arr)
        {
            printf("Not enough memory");
            exit(1);
        }
    for (int i = 0; i < n_elements - 2; i++)
    {
        int left = atoi(elements[i]);
        char op = elements[i + 1]; 
        int right = atoi(elements[i + 2]); 
        int result = 0;
        switch op 
        {
            case '+': 
	        result = left + right;
 		break; 
            case '-':
                result = left - right;
                break;
            case '*':
                result = left * right; 
                break;
            case '%':
                if (right == 0)
                {
                    printf("Division by zero error");
                    free(res_arr);
                    exit(1);
                }
                result = left % right; 
                break; 
            default:
                printf("Unknown operation error");
                free(res_arr);
                exit(1);
        }
        res_arr[i] = result; 
    }
    return res_arr;\\Возвращает результат каждой арифм операции(надо сделать преобразование в символы по аски
}
    

