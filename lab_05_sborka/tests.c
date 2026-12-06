#include <stdio.h>
#include "lab_05.h"

void calculating(
    const char *string,
    int test_points[], 
    int test_n, 
    int test_pass_point, 
    double average_test,  
    int passed_count_test, 
    int unpassed_count_test, 
    int max_indices_test_zero,
    int max_indices_test_one,
    int max_point_test,  
    int max_count_test,
    int check_invariants_test) {

    StudentGrades in;
    GradesStats res;
    in.n = (size_t)test_n;
    in.pass_point = test_pass_point;
    for (int i = 0; i < test_n; i++) {
        in.points[i] = test_points[i];
    }

    analyze_grades(&in, &res);
    print_grades(&in);
    printf("%s\n", string);

    if (average_test != res.average ||
        passed_count_test != res.passed_count ||
        unpassed_count_test != (int)res.unpassed_count ||
        max_indices_test_zero != res.max_indices[0] ||
        (res.max_count > 1 && max_indices_test_one != res.max_indices[1]) ||
        max_point_test != res.max_point ||
        max_count_test != (int)res.max_count ||
        check_invariants_test != check_invariants(&in, &res)) {
            printf("FAIL\n");
        }
        else {
            printf("PASS\n");
        } 
}

void calculating_ins_del(
    const char *string,
    int test_points[], 
    int test_n, 
    int test_pass_point, 
    int test_ins_ind,
    int test_ins_val,
    int test_ins_return,
    int test_del_ind,
    int test_del_return,
    int test_massive_return[],
    int n_return,
    int check_invariants_test
) {
    StudentGrades in;
    GradesStats res;
    Insert_delete_ops dop;
    in.n = (size_t)test_n;
    in.pass_point = test_pass_point;
    for (int i = 0; i < test_n; i++) {
        in.points[i] = test_points[i];
    }
    dop.insert_point_index = test_ins_ind;
    dop.insert_point = test_ins_val;
    dop.delete_point_index = test_del_ind;

    int ins_return = insert_grade(&in, &dop);
    int del_return = delete_grade(&in, &dop);

    analyze_grades(&in, &res);
    if (check_invariants_test == 0) {
        res.passed_count = 999;
    }

    printf("%s\n", string);

    int finale_massive_test = 1;
    for (size_t i = 0; i < in.n; i++) {
        if(in.points[i] != test_massive_return[i]) {
            finale_massive_test = 0;
        }
    }

    if (ins_return != test_ins_return ||
        del_return != test_del_return ||
        (size_t)n_return != in.n ||
        finale_massive_test == 0 ||
        check_invariants_test != check_invariants(&in, &res)) {
            printf("FAIL\n\n");
        }
        else {
            printf("PASS\n\n");
        } 
}

void test_choose(void) {
    calculating("Обычный случай",(int[]){60, 80, 40, 100}, 4, 50, 70.0, 3, 1, 3, -1, 100, 1, 1);
    calculating("Минимальный размер",(int[]){45}, 1, 50, 45.0, 0, 1, 0, -1, 45, 1, 1);
    calculating("Повторы максимума",(int[]){90, 50, 90, 30}, 4, 50, 65.0, 3, 1, 0, 2, 90, 2, 1 );
    calculating("Все сдали",(int[]){50, 75, 100}, 3, 50, 75.0, 3, 0, 2, -1, 100, 1, 1);
    calculating("Никто не сдал",(int[]){10, 25, 49}, 3, 50, 28.0, 0, 3, 2, -1, 49, 1, 1);
}

void insert_delete_test_choose(void) {
    calculating_ins_del("Границы: начало (0)",(int[]){20, 40}, 2, 50, 0, 10, 1, 0, 1, (int[]){20, 40}, 2,  1 );
    calculating_ins_del("Границы: конец (n и n-1)",(int[]){20, 40}, 2, 50, 2, 99, 1, 2, 1, (int[]){20, 40}, 2,  1 );
    calculating_ins_del("Полный массив и удаление хвоста",(int[MAX_STUDENTS]){50}, 100, 50, 0, 80, 0, 99, 1, (int[MAX_STUDENTS]){50}, 99,  1 );
    calculating_ins_del("Некорректные индексы",(int[]){30, 70}, 2, 50, 3, 90, 0, 2, 0, (int[]){30, 70}, 2,  1 );
    calculating_ins_del("Пустой массив (n = 0)",(int[]){0}, 0, 50, 0, 85, 1, 0, 1, (int[]){0}, 0,  1 );
    calculating_ins_del("Нарушение инварианта",(int[]){60, 80}, 2, 50, 1, 70, 1, 0, 1, (int[]){70, 80}, 2, 0 );
}



