#include <iostream>
#include <cmath>
#include <limits>

using namespace std;

// пауза
void waitEnter() {
    cout << "\nНатиснiть Enter, щоб повернутися в меню...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// Завдання 1
// f(x) = 2 * tg(x) * g(x) / (3 * t(x))
// g(x) = 3 * ln(4x + e^x)
// t(x) = 3^x - 2^x

double t1(double x) {
    return pow(3.0, x) - pow(2.0, x);
}

double g1(double x) {
    return 3.0 * log(4.0 * x + exp(x));
}

double f1(double x) {
    double g = g1(x);
    double t = t1(x);
    return 2.0 * tan(x) * g / (3.0 * t);
}

void task1() {
    cout << "\nЗавдання 1\n";
    double x;
    cout << "Введiть x: ";
    cin >> x;

    double t = t1(x);
    double g = g1(x);
    double f = f1(x);

    cout << "t(x) = 3^x - 2^x = " << t << endl;
    cout << "g(x) = 3*ln(4x + e^x) = " << g << endl;
    cout << "f(x) = 2*tg(x)*g(x)/(3*t(x)) = " << f << endl;
}

//Завдання 2
// Дано дiйснi s, t.
// A = f(t, -2s, 1.17) + f(2.2, t, s - t)
// f(a, b, c) = (2a - b - sin(c)) / (5 + |c|)

double f2(double a, double b, double c) {
    return (2.0 * a - b - sin(c)) / (5.0 + fabs(c));
}

void task2() {
    cout << "\nЗавдання 2\n";
    double s, t;
    cout << "Введiть s: ";
    cin >> s;
    cout << "Введiть t: ";
    cin >> t;

    double A = f2(t, -2.0 * s, 1.17) + f2(2.2, t, s - t);

    cout << "A = f(t, -2s, 1.17) + f(2.2, t, s - t) = " << A << endl;
}

//Завдання 3
// Рекурсiя: f(x), x ∈ N, x >= 7
// f(7) = 4
// f(x) = (f(x-1))^2 - 3x, при x > 7

double f3(int x) {
    if (x == 7) {
        return 4.0;
    } else if (x > 7) {
        double prev = f3(x - 1);
        return prev * prev - 3.0 * x;
    } else {
        // для коректностi, якщо х < 7
        return 0.0;
    }
}

void task3() {
    cout << "\nЗавдання 3\n";
    int x;
    cout << "Введiть натуральне x (x >= 7): ";
    cin >> x;

    if (x < 7) {
        cout << "x має бути >= 7.\n";
        return;
    }

    double result = f3(x);
    cout << "f(" << x << ") = " << result << endl;
}

// Завдання 4
// Рекурсiя: f(x, y), x,y ∈ N
// Якщо y = 4 або x = 5:
//     f(x,y) = 2 / (x^2 + 3y - 4)
// Якщо x > 5 i y > 7:
//     f(x,y) = 7*x*f(x-1, y-1) + 2^x

double f4(int x, int y) {
    if (y == 4 || x == 5) {
        return 2.0 / (x * x + 3.0 * y - 4.0);
    } else if (x > 5 && y > 7) {
        return 7.0 * x * f4(x - 1, y - 1) + pow(2.0, x);
    } else {
        // поза умовами – повернемо 0
        return 0.0;
    }
}

void task4() {
    cout << "\nЗавдання 4\n";
    int x, y;
    cout << "Введiть натуральне x: ";
    cin >> x;
    cout << "Введiть натуральне y: ";
    cin >> y;

    double result = f4(x, y);
    cout << "f(" << x << ", " << y << ") = " << result << endl;
}

// завдання 5
// Рекурсiя з допомiжною функцiєю g(x)
// (варiант 15; роблю одну з можливих iнтерпретацiй)
// Нехай:
//   f(7) = 3              (базове значення)
//   g(x) = 3 * ln(f(x-1))
//   f(x) = 3 / (5 * ln(2 * g(x))), x > 7

double f5(int x); // прототип

double g5(int x) {
    return 3.0 * log(f5(x - 1));
}

double f5(int x) {
    if (x == 7) {
        return 3.0;   // базовий випадок
    } else if (x > 7) {
        double gx = g5(x);
        return 3.0 / (5.0 * log(2.0 * gx));
    } else {
        // якщо x < 7 – для безпеки
        return 0.0;
    }
}

void task5() {
    cout << "\nЗавдання 5\n";
    int x;
    cout << "Введiть натуральне x (x >= 7): ";
    cin >> x;

    if (x < 7) {
        cout << "x має бути >= 7.\n";
        return;
    }

    double result = f5(x);
    cout << "f(" << x << ") = " << result << endl;
}

// Завдання 6
// Рекурсiя f(x), x ∈ N, x >= 2  (варiант 15)
// (приблизна iнтерпретацiя таблицi)
// f(x) = 7,                     якщо x = 4k + 2, k ∈ N
// f(x) = x * f(x-1) - e^x + 5,  якщо x < 6 (i не попало в попереднiй випадок)
// f(x) = (f(x-2))^2 + (ln(x-1))^3,  в iнших випадках

double f6(int x) {
    if (x < 2) {
        return 0.0; // поза областю, просто захист
    }

    if (x % 4 == 2) {           // x = 4k + 2
        return 7.0;
    } else if (x < 6) {         // маленькi x, що не потрапили в перший випадок
        return x * f6(x - 1) - exp((double)x) + 5.0;
    } else {                    // усi iншi x
        double val = f6(x - 2);
        return val * val + pow(log(x - 1.0), 3);
    }
}

void task6() {
    cout << "\nЗавдання 6\n";
    int x;
    cout << "Введiть натуральне x (x >= 2): ";
    cin >> x;

    if (x < 2) {
        cout << "x має бути >= 2.\n";
        return;
    }

    double result = f6(x);
    cout << "f(" << x << ") = " << result << endl;
}

//меню

int main() {
    setlocale(LC_ALL, "");  // щоб коректно показувати укр. текст у консолi

    int choice;

    do {
        cout << "Робота 6 — Функції\n";
        cout << "1 - Завдання 1 (f, g, t)\n";
        cout << "2 - Завдання 2 (A = f(...))\n";
        cout << "3 - Завдання 3 (рекурсiя f(x))\n";
        cout << "4 - Завдання 4 (рекурсiя f(x,y))\n";
        cout << "5 - Завдання 5 (рекурсiя з g(x))\n";
        cout << "6 - Завдання 6 (рекурсiйна f(x) з умовами)\n";
        cout << "0 - Вихiд\n";
        cout << "Ваш вибiр: ";

        if (!(cin >> choice)) {
            // якщо введено не число
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка введення. Спробуйте ще раз.\n";
            continue;
        }

        // щоб коректно працювала waitEnter()
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                task1();
                waitEnter();
                break;
            case 2:
                task2();
                waitEnter();
                break;
            case 3:
                task3();
                waitEnter();
                break;
            case 4:
                task4();
                waitEnter();
                break;
            case 5:
                task5();
                waitEnter();
                break;
            case 6:
                task6();
                waitEnter();
                break;
            case 0:
                cout << "Вихiд з програми.\n";
                break;
            default:
                cout << "Невiрний пункт меню. Спробуйте ще раз.\n";
        }

    } while (choice != 0);

    return 0;
}
