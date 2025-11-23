#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "calculate.h"
#include "decode.h"

int is_number(const char* str)
{
    if (!str || *str == '\0')
    {
        printf("one of arguments is empty\n");
	return 0;
    }

    char* endptr;
    strtol(str, &endptr, 10);
    return *endptr == '\0';
}

int is_operator(const char* str)
{
    return strlen(str) == 1 && (str[0] == '+' || str[0] == '-' || str[0] == '*' || str[0] == '%');   
}

void print_results(int* results, int n_operations)
{
    for (int i = 0; i < n_operations; i++)
    {
        printf("Ответ №%d: %d\n", i + 1, results[i]);
    }
}

int main(int argc, char* argv[])
{
    if (argc < 6)
    {
        printf("Ошибка: недостаточно аргументов\n");
        printf("Использование: %s <операнд1> <оператор> <операнд2> ... -k <ключ>\n", argv[0]);
        return 1;
    }
    int k_index = -1;
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-k") == 0)
        {
            k_index = i;
            break;
        }
    }

    if (k_index == -1)
    {
        printf("flag -k missing\n");
        return 1;
    }

    if (k_index == argc - 1)
    {
        printf("value of flag -k missing\n");
        return 1;
    }
    if (!is_number(argv[k_index + 1]))
    {
        printf("flag should be integer\n");
        return 1;
    }

    int n_elements = k_index - 1;
    if (n_elements < 3)
    {
        printf("not enough elements\n");
        return 1;
    }
    for (int i = 1; i < k_index; i += 3) {
        if (!is_number(argv[i])) {
            printf("argument #%d should be integer\n", i);
            return 1;
        }
        if (!is_operator(argv[i + 1])) {
            printf("argument #%d should be operator (+, -, *, %%)\n", i + 1);
            return 1;
        }
        if (!is_number(argv[i + 2])) {
            printf("argument #%d should be integer\n", i + 2);
            return 1;
        }
    }

    int key = atoi(argv[k_index + 1]);
    int* results = calculate(argv + 1, n_elements);
    int n_operations = n_elements / 3;
    
    print_results(results, n_operations);
    
    char* result_string = decode(results, n_operations, key);
    printf("Результирующая строка: %s\n", result_string);
    
    free(results);
    free(result_string);

    return 0;
}
