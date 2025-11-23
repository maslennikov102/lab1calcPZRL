#include <stdio.h>
#include <stdlib.h>
#include <string.h> 
#include "decode.h"
char* decode(int* res_arr, int n_elements, int k) \\ преобразовывает результат calculate в строку, учитывая флаг
{
    char* res_str = (char*)malloc((n_elements + 1)*sizeof(char));
    if (!res_str)
    {
        printf("Not enough memory");
        exit(1);
    }
    for (int i = 0; i < n_elements; i++)
    {
        res_str[i] = res_arr[i] - k; 
    } 
    res_str[n_elements] = '\0';
    return res_str; 
}


