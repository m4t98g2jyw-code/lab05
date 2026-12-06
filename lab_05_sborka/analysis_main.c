#include <stdio.h>
#include "lab_05.h"

void run_visits_experiment(const StudentGrades *in, GradesStats *res) {

    GradesStats res_one = *res;
    size_t pass_one = analyze_grades_one_pass(in, &res_one);
    size_t pass_multi = analyze_grades_multi_pass(in, res);

    int test = 1;
    if (res_one.sum != res->sum ||
         res_one.max_point != res->max_point ||
          res_one.max_count != res->max_count ||
           res_one.passed_count != res->passed_count) {
            test = 0;
    }
    else {
        for (size_t i = 0; i < res->max_count; i++) {
            if (res_one.max_indices[i] != res->max_indices[i]) {
                test = 0;
            }
        }
        for (size_t i = 0; i < res->unpassed_count; i++) {
            if (res_one.unpassed_values[i] != res->unpassed_values[i] ||
            res_one.unpassed_indices[i] != res->unpassed_indices[i]) {
                test = 0;
            }
        }
    }
    printf("Кол-во прохождений one: %zu, Кол-во прохождений multi: %zu\n\n", pass_one, pass_multi);
    if ((test == 1) && (pass_multi == 3 * pass_one)) {
        printf("Вердикт проверки корректности вычислений на тесте one/multi: PASS\n");
    }
    else {
        printf("Вердикт проверки корректности вычислений на тесте one/multi: FAIL\n");
    }
    printf("Вывод: соотношение проходов 1:3 тк в one объединяется 3 прохода\n\n");
}
