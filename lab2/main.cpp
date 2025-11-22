#include <iostream>  // Ввод-вывод
#include <cmath>     // Математические функции

const double x0 = 1;    // Начальная точка
const double t = 1;     // Шаг поиска
const double e = 0.01;  // Точность
double delta, a0, b0, x1, xk1, xk;  // Глобальные переменные

double func(double x){  // Целевая функция f(x) = (x-5)^2
    return (x - 5) * (x - 5);
}

double algorithm_svena(double (*f)(double)){  // Алгоритм Свенна
    if (f(x0 - t) >= f(x0) && f(x0 + t) >= f(x0)){  // Проверка: минимум в x0
        a0 = x0 - t;  // Левая граница
        b0 = x0 + t;  // Правая граница
    } 
    else if (f(x0 - t) <= f(x0) && f(x0 + t) <= f(x0)){  // Проверка: максимум в x0
        std::cout << "Точка x0 является максимумом, алгоритм неприменим\n";
        return 0;  // Возврат ошибки
    } 
    else {  // Поиск направления убывания
        if (f(x0 + t) < f(x0)) {  // Убывание вправо
            delta = t;      // Положительный шаг
            a0 = x0;        // Левая граница
            x1 = x0 + t;    // Первая точка
        } else {            // Убывание влево
            delta = -t;     // Отрицательный шаг
            b0 = x0;        // Правая граница
            x1 = x0 - t;    // Первая точка
        }

        xk = x1;            // Текущая точка
        xk1 = x1 + delta;   // Следующая точка
        
        while (true){       // Цикл поиска границ
            if (f(xk1) >= f(xk)){  // Найден минимум
                if (delta > 0){    // Движение вправо
                    b0 = xk1;      // Правая граница
                } else {           // Движение влево
                    a0 = xk1;      // Левая граница
                }
                break;  // Выход из цикла
            }
            delta *= 2;     // Удвоение шага
            xk = xk1;       // Сдвиг точек
            xk1 = xk + delta;  // Новая следующая точка
        }
    }
    return 1;  // Успешное завершение
}

double quarter_division_method(double (*f)(double), double a, double b, double epsilon) {  // Метод деления на 4 части
    int n = 0;                    // Счетчик итераций
    double ak = a, bk = b, L0 = b - a;  // Границы и начальная длина
    
    while (true) {                // Основной цикл
        double ck = (ak + bk) / 2.0;  // Средняя точка
        double L = bk - ak;           // Текущая длина
        
        if (L < epsilon) {            // Проверка точности
            double R = L / L0;        // Характеристика сходимости
            std::cout << "Итераций: " << n << ", R(n) = " << R << ", теор. R(n) = " << pow(0.5, n/2.0) << std::endl;
            std::cout << "x* = " << ck << ", f(x*) = " << f(ck) << std::endl;
            return ck;  // Возврат результата
        }
        
        double yk = ak + L / 4.0;     // Точка 1/4
        double zk = bk - L / 4.0;     // Точка 3/4
        
        if (f(yk) < f(ck)) {          // Минимум в левой половине
            bk = ck;                  // Сужение справа
        } else if (f(zk) < f(ck)) {   // Минимум в правой половине
            ak = ck;                  // Сужение слева
        } else {                      // Минимум в центре
            ak = yk;                  // Сужение с обеих сторон
            bk = zk;
        }
        n++;  // Увеличение счетчика
    }
}

double golden_section_method(double (*f)(double), double a, double b, double epsilon) {  // Метод золотого сечения
    const double phi = (3.0 - sqrt(5.0)) / 2.0;  // Коэффициент золотого сечения
    int n = 1;                        // Счетчик итераций
    double ak = a, bk = b, L0 = b - a;  // Границы и начальная длина
    
    double yk = ak + phi * (bk - ak);  // Первая точка золотого сечения
    double zk = ak + bk - yk;          // Вторая точка золотого сечения
    
    while (true) {                     // Основной цикл
        double fyk = f(yk);            // Значение в первой точке
        double fzk = f(zk);            // Значение во второй точке
        
        if (fyk <= fzk) {              // Минимум в левой части
            bk = zk;                   // Новая правая граница
            zk = yk;                   // Переиспользование точки
            yk = ak + bk - yk;         // Новая левая точка
        } else {                       // Минимум в правой части
            ak = yk;                   // Новая левая граница
            yk = zk;                   // Переиспользование точки
            zk = ak + bk - zk;         // Новая правая точка
        }
        
        double L = fabs(bk - ak);      // Текущая длина
        if (L < epsilon) {             // Проверка точности
            double x_star = (ak + bk) / 2.0;  // Результат
            double R = L / L0;         // Характеристика сходимости
            std::cout << "Итераций: " << n << ", R(n) = " << R << ", теор. R(n) = " << pow(0.618, n-1) << std::endl;
            std::cout << "x* = " << x_star << ", f(x*) = " << f(x_star) << std::endl;
            return x_star;  // Возврат результата
        }
        n++;  // Увеличение счетчика
    }
}

double fibonacci_method(double (*f)(double), double a, double b, double epsilon) {  // Метод Фибоначчи
    int fib[50] = {1, 1};             // Массив чисел Фибоначчи
    int n = 1;                        // Индекс числа Фибоначчи
    while (n < 49 && fib[n] < (b - a) / epsilon) {  // Поиск нужного числа Фибоначчи с проверкой границ
        n++;                          // Увеличение индекса
        fib[n] = fib[n-1] + fib[n-2]; // Вычисление следующего числа
    }
    
    double ak = a, bk = b, L0 = b - a;  // Границы и начальная длина
    double yk = ak + (double)fib[n-2] / fib[n] * (bk - ak);  // Первая точка
    double zk = ak + (double)fib[n-1] / fib[n] * (bk - ak);  // Вторая точка
    
    for (int k = 1; k < n-1; k++) {   // Основной цикл
        if (f(yk) > f(zk)) {          // Минимум в правой части
            ak = yk;                  // Новая левая граница
            yk = zk;                  // Переиспользование точки
            zk = ak + (double)fib[n-k-1] / fib[n-k] * (bk - ak);  // Новая правая точка
        } else {                      // Минимум в левой части
            bk = zk;                  // Новая правая граница
            zk = yk;                  // Переиспользование точки
            yk = ak + (double)fib[n-k-2] / fib[n-k] * (bk - ak);  // Новая левая точка
        }
    }
    
    double x_star = (ak + bk) / 2.0;  // Результат
    double R = (bk - ak) / L0;        // Характеристика сходимости
    std::cout << "Итераций: " << n-2 << ", R(n) = " << R << std::endl;
    std::cout << "x* = " << x_star << ", f(x*) = " << f(x_star) << std::endl;
    return x_star;  // Возврат результата
}

int main(){  // Главная функция
    std::cout << "1) Алгоритм Свенна:" << std::endl;  // Вывод заголовка
    algorithm_svena(func);  // Вызов алгоритма Свенна
    std::cout << "Интервал: [" << a0 << ", " << b0 << "]\n\n";  // Вывод интервала
    
    std::cout << "2) Метод деления на четыре части:" << std::endl;  // Вывод заголовка
    quarter_division_method(func, a0, b0, e);  // Вызов метода деления
    
    std::cout << "\n3) Метод золотого сечения:" << std::endl;  // Вывод заголовка
    golden_section_method(func, a0, b0, e);  // Вызов метода золотого сечения
    
    std::cout << "\n4) Метод Фибоначчи:" << std::endl;  // Вывод заголовка
    fibonacci_method(func, a0, b0, e);  // Вызов метода Фибоначчи
}