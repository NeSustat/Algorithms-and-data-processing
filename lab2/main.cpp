#include <iostream>
#include <cmath>

const double x0 = 1;
const double t = 1;
const double e = 0.01;
double delta, a0, b0, x1, k, xk1, xk;

double func(double x){
    return (x - 5) * (x - 5);
}

double aloritm_svena(double (*f)(double)){
    if (f(x0 - t) >= f(x0) && f(x0 + t) >= f(x0)){
        std::cout << x0 - t << " " << x0 + t << '\n';
    } 
    else if (f(x0 - t) <= f(x0) && f(x0 + t) <= f(x0)){
        std::cout << "Точка x0 является максимумом, алгоритм неприменим\n";
        return 0;
    } 
    else {
        if (f(x0 + t) < f(x0)) {
            delta = t;
            a0 = x0;
            x1 = x0 + t;
        } else {
            delta = -t;
            b0 = x0;
            x1 = x0 - t;
        }

        xk = x1;
        xk1 = x1 + delta;
        
        while (true){
            if (f(xk1) >= f(xk)){
                if (delta > 0){
                    b0 = xk1; 
                } else {
                    a0 = xk1;
                }
                std::cout << a0 << " " << b0 << '\n';
                break;
            }
            delta *= 2;
            xk = xk1;
            xk1 = xk + delta;
        }
    }
    return 1;
}



int main(){
    aloritm_svena(func);
}