#include <stdio.h>
#include <math.h>
#include "lab_05.h"


int read_valid_int(const char *prompt, double min, double max) {
    printf("%s", prompt); 
    double value;

    int validelity_value = scanf("%lf", &value);
    while (getchar() != '\n');
    while (validelity_value != 1 || value - floor(value) > EPSILON || value < min || value > max || isfinite(value) != 1) {
        printf("Данные невалидны. Введите заново: ");
        validelity_value = scanf("%lf", &value);
        while (getchar() != '\n');
    }
    return (int)value;
}

void input_data(StudentGrades *in) {
    in->n = (size_t)read_valid_int("Введите кол-во оценок: ", 1, MAX_STUDENTS);
    for(size_t i = 0; i < in->n; i++) {
        in->points[i] =  read_valid_int("Введите оценку: ", 0, 100);
    }
    in->pass_point   = read_valid_int("Введите проходной балл: ", 0, 100);
}

void print_grades(const StudentGrades *in) {
    if (in->n == 0) {
        printf("Результатов не осталось\n");
        return;
    }
    else {
        printf("Номер и оценка: \n");
        for (size_t i = 0; i < in->n; i++) {
            printf("%zu -- %d\n\n", i + 1, in->points[i]);
        }
    }
}

void analyze_grades(const StudentGrades *in, GradesStats *res) {
    if (in->n == 0) {
        return;
    }
    else {
        res->max_point = in->points[0];
        res->sum = in->points[0];
        res->max_count = 1;
        res->max_indices[0] = 0;
        for (size_t i = 1; i < in->n; i++) {
            res->sum += in->points[i];
            if (in->points[i] == res->max_point) {
                res->max_indices[res->max_count] = (int)i;
                (res->max_count)++;
            }
            else if (in->points[i] > res->max_point) {
                res->max_point = in->points[i];
                res->max_count = 1;
                res->max_indices[0] = (int)i;
            }
        }
        res->average = round((double)res->sum/(double)in->n);

        res->unpassed_count = 0;
        res->passed_count = 0;
        for (size_t i = 0; i < in->n; i++) {
            if (in->points[i] >= in->pass_point) {
                (res->passed_count)++;
            }
            else {
                res->unpassed_values[res->unpassed_count] = in->points[i];
                res->unpassed_indices[res->unpassed_count] = (int)i;
                (res->unpassed_count)++;
            }
        }
    }
}

void print_stats(const StudentGrades *in, const GradesStats *res) {
    if (in->n == 0) {
        return;
    }
    else {
        printf("Средний балл: %.0lf\n", res->average);
        printf("Число сдавших: %d\n", res->passed_count);
        printf("Номер и результат первого максимума: %d -- %d\n", res->max_indices[0] + 1, res->max_point);

        printf("Максимальные результаты (номера):\n");
        for (size_t i = 0; i < res->max_count; i++) {
            printf("%d\n", res->max_indices[i]+1);
        }

        if (res->unpassed_count > 0) {
            printf("Несдавшие (номер и результат):\n");
            for (size_t i = 0; i < res->unpassed_count; i++) {
                printf("%d -- %d\n", res->unpassed_indices[i]+1, res->unpassed_values[i]);
            }
        } else {
            printf("Все сдали\n");
        }

        if (res->unpassed_count == in->n) {
            printf("Никто не сдал\n");
        }
        printf("\n");
    }
}


int insert_grade(StudentGrades *in, const Insert_delete_ops *dop) {
    if (in->n >= MAX_STUDENTS || dop->insert_point_index < 0 || (size_t)dop->insert_point_index > in->n) {
        return 0;
    }
    int i = (int)in->n - 1;
    while (i >= dop->insert_point_index) {
        in->points[i+1] = in->points[i];
        i--;
    }
    in->points[dop->insert_point_index] = dop->insert_point;
    (in->n)++;
    return 1;
}

int delete_grade(StudentGrades *in, const Insert_delete_ops *dop) {
    if (in->n == 0 || dop->delete_point_index < 0 || (size_t)dop->delete_point_index >= in->n) {
        return 0;
    }
    size_t i = (size_t)dop->delete_point_index;
    while (i < in->n-1) {
        in->points[i] = in->points[i+1];
        i++;
    }
    in->points[in->n - 1] = 0;
    (in->n)--;
    return 1;
}

void main_one_time_performance(void) {
    StudentGrades in;
    GradesStats res;
    Insert_delete_ops dop;

    input_data(&in);
    print_grades(&in);
    analyze_grades(&in, &res);
    print_stats(&in, &res);
    if (check_invariants(&in, &res) == 1) {
        printf("PASS\n");
    }
    else {
        printf("FAIL\n");
    }
    if (in.n >= MAX_STUDENTS) {
        printf("Вставить элемент нельзя, тк уже слишком много эл-ов\n");
    }
    else {
        dop.insert_point = read_valid_int("Введите результат апелляции: ", 0, 100);
        dop.insert_point_index = read_valid_int("Введите номер вставки введенного балла: ", 1, (double)in.n+1) - 1;
        insert_grade(&in, &dop); 
        printf("Обновленные результаты: \n\n");
        print_grades(&in);
        analyze_grades(&in, &res);
        print_stats(&in, &res);
        if (check_invariants(&in, &res) == 1) {
            printf("PASS\n");
        }
        else {
            printf("FAIL\n");
        }
    }
    printf("Обновленные результаты: \n\n");
    print_grades(&in);
    analyze_grades(&in, &res);
    print_stats(&in, &res);
    if (check_invariants(&in, &res) == 1) {
        printf("PASS\n");
    }
    else {
        printf("FAIL\n");
    }

    if (in.n == 0) {
        printf("Элементов для удаления не существует\n");
    }
    else {
        dop.delete_point_index = read_valid_int("Введите номер удаляемого балла: ", 1, (double)in.n)-1;
        delete_grade(&in, &dop);
    }
    if (in.n == 0) {
        printf("Элементов для анализа не осталось\n");
    }
    else {
        printf("Обновленные результаты: \n\n");
        print_grades(&in);
        analyze_grades(&in, &res);
        print_stats(&in, &res);
        if (check_invariants(&in, &res) == 1) {
            printf("PASS\n\n");
        }
        else {
            printf("FAIL\n\n");
        }
    }
    /*
    printf("----------------------------------------------\n");
    printf("РЕЗУЛЬТАТЫ ТЕСТОВ\n\n");

    run_visits_experiment(&in, &res);
    for (size_t i = 0; i < in.n; i++) {
        in.points[i] = 0;
    }
    in.n = 0;
    test_choose();
    insert_delete_test_choose();
    */
}






