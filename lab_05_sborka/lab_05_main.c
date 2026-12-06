#include <stdio.h>
#include "lab_05.h"

int main(void) {
    int chislo_raschetov;
    int valid_chislo_rasch;

    //  Для удобства вводим цикл для увеличения кол-ва подсчетов. Теперь можно не перезапускать программу несколько раз чтоы вычислить ряд случаев. //

    printf("Введите число желаемых попыток рассчетов: ");
    valid_chislo_rasch = scanf("%d", &chislo_raschetov);
    while (valid_chislo_rasch != 1 || chislo_raschetov <= 0) {
        printf("Невалидные, или не соответствующие ожидаемым входные данные! Введите данные повторно: ");
        scanf("%*[^\n]"); 
        scanf("%*c");
        valid_chislo_rasch = scanf("%d", &chislo_raschetov);
    }
    scanf("%*[^\n]"); 
    scanf("%*c");

    for (int tep = 0; tep < chislo_raschetov; tep++) {
        main_one_time_performance();
    }
    return 0;
}


