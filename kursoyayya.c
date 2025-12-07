#include <stdio.h>
#include <math.h>
#include <float.h>
#include <locale.h>

// вычисл f(x)
double f(double x) {
    if (x < -2) {
        return 1.0 / log(fabs(x));
    }
    else if (x < 1) {
        return cos(x * x) * exp(-x);
    }
    else {
       
        double sum = 0;
        for (int n = 0; n <= 5; n++) {
            int exponent = 2 * n + 1;
            int denominator = 2 * n + 1;
            double term = pow(x, exponent) / denominator;
            sum += term;
        }
        return sum;
    }
}

// Проверка обл
int is_defined(double x) {
    return !(x < -2 && fabs(x) <= 1);
}

//  Знач в точ
void calculate_value() {
    double x;
    printf("Введите x: ");
    scanf("%lf", &x);

    if (!is_defined(x)) {
        printf("Ошибка: функция не определена при x = %.2f\n", x);
        return;
    }

    printf("f(%.4f) = %.6f\n", x, f(x));
}

//  Таблица зна
void create_table() {
    double a, b;
    int points;

    printf("Введите начало интервала: ");
    scanf("%lf", &a);
    printf("Введите конец интервала: ");
    scanf("%lf", &b);
    printf("Введите количество точек: ");
    scanf("%d", &points);

    if (a >= b || points <= 0) {
        printf("Ошибка: некорректные параметры\n");
        return;
    }

    printf("\n%10s %12s\n", "x", "f(x)");
    printf("----------------------------\n");

    double step = (b - a) / (points - 1);
    for (int i = 0; i < points; i++) {
        double x = a + i * step;
        printf("%10.4f ", x);

        if (is_defined(x)) {
            printf("%12.6f\n", f(x));
        }
        else {
            printf("%12s\n", "не определена");
        }
    }
}

// Операция 3: Поиск экстремумов
void find_extremum() {
    double a, b;

    printf("Введите начало отрезка: ");
    scanf("%lf", &a);
    printf("Введите конец отрезка: ");
    scanf("%lf", &b);

    if (a >= b) {
        printf("Ошибка: некорректный отрезок\n");
        return;
    }

    int points = 1000;
    double step = (b - a) / points;
    double min_val = DBL_MAX, max_val = -DBL_MAX;
    double min_x = a, max_x = a;
    int found = 0;

    for (int i = 0; i <= points; i++) {
        double x = a + i * step;

        if (is_defined(x)) {
            double y = f(x);
            found = 1;

            if (y < min_val) { min_val = y; min_x = x; }
            if (y > max_val) { max_val = y; max_x = x; }
        }
    }

    if (!found) {
        printf("Функция не определена на отрезке\n");
    }
    else {
        printf("Минимум: f(%.4f) = %.6f\n", min_x, min_val);
        printf("Максимум: f(%.4f) = %.6f\n", max_x, max_val);
    }
}

//  Поиск x по Y
void find_x_by_y() {
    double y_target;
    printf("Введите Y: ");
    scanf("%lf", &y_target);

    int found = 0;
    printf("Решения f(x) = %.4f:\n", y_target);

    double intervals[][2] = { {-10, -2.1}, {-2, 1}, {1, 10} };

    for (int i = 0; i < 3; i++) {
        double a = intervals[i][0], b = intervals[i][1];
        double step = (b - a) / 100;

        for (int j = 0; j < 100; j++) {
            double x1 = a + j * step;
            double x2 = x1 + step;

            if (is_defined(x1) && is_defined(x2)) {
                double y1 = f(x1) - y_target;
                double y2 = f(x2) - y_target;

                if (y1 * y2 <= 0) {
                    double root = (x1 + x2) / 2;
                    if (is_defined(root)) {
                        printf("x = %.6f (f(x) = %.6f)\n", root, f(root));
                        found = 1;
                    }
                }
            }
        }
    }

    if (!found) printf("Решений не найдено\n");
}

//  Производная
void calculate_derivative() {
    double x;
    printf("Введите x: ");
    scanf("%lf", &x);

    double h = 1e-6;

    if (!is_defined(x) || !is_defined(x + h) || !is_defined(x - h)) {
        printf("Ошибка: функция не определена в окрестности точки\n");
        return;
    }

    double derivative = (f(x + h) - f(x - h)) / (2 * h);
    printf("f'(%.4f) = %.6f\n", x, derivative);
}

//  меню
int main() {
    int choice;

    setlocale(LC_ALL, "RUS");

    printf("Программа для работы с кусочно-заданной функцией:\n");
    printf("f(x) = 1/ln|x|, x < -2\n");
    printf("f(x) = cos(x^2)*e^(-x), -2 < x < 1\n");
    printf("f(x) = E x^(2n+1)/(2n+1), x >= 1\n\n");

    do {
        printf("\n=== МЕНЮ ===\n");
        printf("1. Значение функции в точке\n");
        printf("2. Таблица значений на интервале\n");
        printf("3. Поиск минимума/максимума на отрезке\n");
        printf("4. Поиск x: f(x) = Y\n");
        printf("5. Производная в точке\n");
        printf("0. Выход\n");
        printf("Выберите операцию: ");

        scanf("%d", &choice);

        switch (choice) {
        case 1: calculate_value(); break;
        case 2: create_table(); break;
        case 3: find_extremum(); break;
        case 4: find_x_by_y(); break;
        case 5: calculate_derivative(); break;
        case 0: printf("Выход из программы\n"); break;
        default: printf("Неверный выбор. Попробуйте снова.\n");
        }

    } while (choice != 0);

    return 0;
}