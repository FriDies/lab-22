#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#include <stdlib.h>

#define MAXN 100

typedef double (*TFun)(double);

double funy(double x);
double funv(double x);
double funs(double x);
int outrez(TFun f, double xn, double xk, double h);
int plot(double x0, double x1, TFun f);
int action(TFun f, double xmin, double xmax);

int main()
{
    int choice, fchoice, n, ch;
    double a, b, h, xval, res, dx;
    TFun fptr = NULL;
    const char* fname = "";

    system("chcp 1251 > nul");
    setlocale(LC_CTYPE, "RUS");

    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА 22 =====\n");
        printf("1 - Вычислить значение функции\n");
        printf("2 - Табулировать функцию\n");
        printf("3 - ДЗ: Проверка пересечения оси Y (action)\n");
        printf("4 - Построить график\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &choice) != 1)
        {
            while ((ch = getchar()) != '\n' && ch != EOF);
            choice = -1;
            printf("Ошибка: введите целое число\n");
            continue;
        }

        if (choice >= 1 && choice <= 4)
        {
            printf("Выберите функцию (1 - Y(x), 2 - V(x), 3 - S(x)): ");
            if (scanf("%d", &fchoice) != 1)
            {
                while ((ch = getchar()) != '\n' && ch != EOF);
                fchoice = 0;
            }

            if (fchoice == 1) { fptr = funy; fname = "Y(x)"; }
            else if (fchoice == 2) { fptr = funv; fname = "V(x)"; }
            else if (fchoice == 3) { fptr = funs; fname = "S(x)"; }
            else
            {
                printf("Ошибка: неверный выбор функции\n");
                choice = -1;
            }
        }

        switch (choice)
        {
        case -1:
            break;
        case 1:
            printf("Введите x: ");
            if (scanf("%lf", &xval) != 1)
            {
                while ((ch = getchar()) != '\n' && ch != EOF);
                printf("Ошибка: некорректный ввод x\n");
            }
            else
            {
                res = fptr(xval);
                if (!isfinite(res))
                    printf("Результат: не определено (x вне ОДЗ)\n");
                else
                    printf("Результат %s: %.4lf\n", fname, res);
            }
            break;

        case 2:
            printf("Введите a, b и шаг h: ");
            if (scanf("%lf %lf %lf", &a, &b, &h) != 3)
            {
                while ((ch = getchar()) != '\n' && ch != EOF);
                printf("Ошибка: некорректный ввод\n");
            }
            else if (h <= 0.0 || a > b)
            {
                printf("Ошибка: неверный интервал или шаг\n");
            }
            else
            {
                outrez(fptr, a, b, h);
            }
            break;

        case 3:
            printf("Введите xmin и xmax для проверки: ");
            if (scanf("%lf %lf", &a, &b) != 2)
            {
                while ((ch = getchar()) != '\n' && ch != EOF);
                printf("Ошибка: некорректный ввод\n");
            }
            else if (a > b)
            {
                printf("Ошибка: xmin должно быть <= xmax\n");
            }
            else
            {
                if (action(fptr, a, b))
                    printf("Функция %s ПЕРЕСЕКАЕТ ось ординат на [%.2lf; %.2lf]\n", fname, a, b);
                else
                    printf("Функция %s НЕ пересекает ось ординат на [%.2lf; %.2lf]\n", fname, a, b);
            }
            break;

        case 4:
            printf("Введите границы графика (x0 x1): ");
            if (scanf("%lf %lf", &a, &b) != 2)
            {
                while ((ch = getchar()) != '\n' && ch != EOF);
                printf("Ошибка: некорректный ввод границ\n");
            }
            else if (a >= b)
            {
                printf("Ошибка: должно быть x0 < x1\n");
            }
            else
            {
                if (!plot(a, b, fptr))
                    printf("Ошибка: на заданном интервале функция не определена\n");
            }
            break;

        case 0:
            printf("Завершение работы.\n");
            break;

        default:
            printf("Ошибка: неверный пункт меню\n");
            break;
        }
    } while (choice != 0);
    return 0;
}

double funy(double x)
{
    if (x <= 0.0) return NAN;
    return log(fabs(sqrt(pow(x, 3))));
}

double funv(double x)
{
    double t;
    if (x > 1.0)
    {
        if (fabs(cos(x * x - 1.0)) < 1e-12) return NAN;
        t = tan(x * x - 1.0);
        if (t < 0.0) return NAN;
        return sqrt(t);
    }
    else if (x >= 0.0)
    {
        return -2.0 * x;
    }
    else
    {
        return exp(cos(x));
    }
}

double funs(double x)
{
    double t;
    if (fabs(x + 1.0) < 1e-12) return NAN;
    t = (x - 1.0) / (x + 1.0);
    return t + pow(t, 3) / 3.0 + pow(t, 5) / 5.0 + pow(t, 7) / 7.0;
}

int outrez(TFun f, double xn, double xk, double h)
{
    double x, y;
    for (x = xn; x <= xk + 0.0001; x += h)
    {
        y = f(x);
        if (!isfinite(y)) printf("| x = %5.2lf | y =  не опр. |\n", x);
        else printf("| x = %5.2lf | y = %8.4lf |\n", x, y);
    }
    return 0;
}

int action(TFun f, double xmin, double xmax)
{
    if (xmin > 0.0 || xmax < 0.0)
    {
        return 0;
    }

    double y0 = f(0.0);
    if (!isfinite(y0))
    {
        return 0;
    }

    return 1;
}

int plot(double x0, double x1, TFun f)
{
    char screen[60][40];
    double x, y[60];
    double ymin, ymax, hx, hy;
    int i, j, xz, yz, hasvalid;

    hx = (x1 - x0) / (60 - 1);
    hasvalid = 0;
    ymin = 0.0;
    ymax = 0.0;

    for (i = 0, x = x0; i < 60; i++, x += hx)
    {
        y[i] = f(x);
        if (isfinite(y[i]))
        {
            if (!hasvalid)
            {
                ymin = y[i];
                ymax = y[i];
                hasvalid = 1;
            }
            else
            {
                if (y[i] < ymin) ymin = y[i];
                if (y[i] > ymax) ymax = y[i];
            }
        }
    }

    if (!hasvalid) return 0;

    hy = (ymax - ymin) / (40 - 1);
    if (hy == 0.0) hy = 1.0;
    yz = (int)floor(ymax / hy + 0.5);
    xz = (int)floor((0.0 - x0) / hx + 0.5);

    for (j = 0; j < 40; j++)
    {
        for (i = 0; i < 60; i++)
        {
            if (j == yz && i == xz) screen[i][j] = '+';
            else if (j == yz) screen[i][j] = '-';
            else if (i == xz) screen[i][j] = '|';
            else screen[i][j] = ' ';
        }
    }

    for (i = 0; i < 60; i++)
    {
        if (isfinite(y[i]))
        {
            j = (int)floor((ymax - y[i]) / hy + 0.5);
            if (j >= 0 && j < 40) screen[i][j] = '*';
        }
    }

    for (j = 0; j < 40; j++)
    {
        for (i = 0; i < 60; i++) putchar(screen[i][j]);
        putchar('\n');
    }
    return 1;
}