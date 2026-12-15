#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

// прототипи процедур для завдань
void task1();
void task2();
void task3();

// допоміжні функції для коректного вводу (Завдання 4)
int input_int(const char* msg, int min_v);
double input_double(const char* msg, double min_v);

int main() {
    int menu;
    do {
        cout << "\n1 - Task 1 (Geom var 5)\n";
        cout << "2 - Task 2 (Sum var 13)\n";
        cout << "3 - Task 3 (Series var 35)\n";
        cout << "-1 - Exit\n";
        cout << "Task number: ";
        cin >> menu;

        if (!cin) {
            cin.clear();
            cin.ignore(1000, '\n');
            menu = 0;
        }

        switch (menu) {
            case 1: task1(); break;
            case 2: task2(); break;
            case 3: task3(); break;
            case -1: cout << "Exit ..." << endl; break;
            default: cout << "Wrong task!" << endl;
        }
    } while (menu != -1);

    return 0;
}

// функція вводу цілого числа з перевіркою
int input_int(const char* msg, int min_v) {
    int val;
    while (true) {
        cout << msg;
        cin >> val;
        if (!cin || val < min_v) {
            cout << "Pomylka! Vvedit tsile chyslo >= " << min_v << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        } else {
            return val;
        }
    }
}

// функція вводу дійсного числа з перевіркою
double input_double(const char* msg, double min_v) {
    double val;
    while (true) {
        cout << msg;
        cin >> val;
        if (!cin || val <= min_v) {
            cout << "Pomylka! Vvedit chyslo > " << min_v << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        } else {
            return val;
        }
    }
}

// Завдання 1 (варіант 5 - два червоних кола)
void task1() {
    cout << "--- Task 1 (var 5) ---" << endl;
    double r1 = input_double("Vvedit r1: ", 0);
    double r2 = input_double("Vvedit r2 (r2 > r1): ", r1);
    double a = input_double("Vvedit vidstan a: ", 0);
    int n = input_int("Vvedit kilkist tochok n: ", 1);

    // координати центрів внутрішніх кіл під кутом 45 градусів
    double d = a * sqrt(2.0) / 2.0; 
    int count = 0;

    for (int i = 1; i <= n; i++) {
        double x, y;
        cout << "Tochka " << i << " (x y): ";
        cin >> x >> y;
        if (!cin) {
            cout << "Ne chyslo! Sprobuyte shche raz." << endl;
            cin.clear();
            cin.ignore(1000, '\n');
            i--;
            continue;
        }

        // перевірка потрапляння в 1-е коло (-d, d) або 2-е коло (d, -d)
        double dist1 = (x + d) * (x + d) + (y - d) * (y - d);
        double dist2 = (x - d) * (x - d) + (y + d) * (y + d);

        if (dist1 <= r1 * r1 || dist2 <= r1 * r1) {
            count++;
        }
    }

    cout << "Kilkist tochok v oblasti: " << count << endl;
}

// Завдання 2 (варіант 13, вивід кожного 3-го елемента для парного 16 варіанта)
void task2() {
    cout << "--- Task 2 (var 13) ---" << endl;
    double x;
    cout << "Vvedit x: ";
    cin >> x;
    while (!cin) {
        cout << "Pomylka! Vvedit x: ";
        cin.clear();
        cin.ignore(1000, '\n');
        cin >> x;
    }

    int n = input_int("Vvedit naturalne n: ", 1);

    double sum = 0;
    double px = 1;   // для степеня x^k
    double fact = 1; // для факторіалу (k-1)!

    for (int k = 1; k <= n; k++) {
        px *= x; // тепер px = x^k
        if (k > 1) {
            fact *= (k - 1); // тепер fact = (k-1)!
        }
        double xs = (px + 1.0) / fact;
        sum += xs;

        // парний варіант (16) -> виводимо кожен третій елемент
        if (k % 3 == 0) {
            cout << "Element k=" << k << ": " << xs << endl;
        }
    }

    cout << "Suma = " << sum << endl;
}

// Завдання 3 (варіант 35 - дослідження ряду)
void task3() {
    cout << "--- Task 3 (var 35) ---" << endl;
    double x = input_double("Vvedit x (x > 0): ", 0);
    double e = input_double("Vvedit e (napryklad 0.0001): ", 0);
    double g = input_double("Vvedit g (napryklad 1000): ", 1);

    double sum = 0;
    double u = 0;
    int n = 1;
    int sign = -1;     // (-1)^n для n=1 дорівнює -1
    double p = 1.0;    // (3x - 1)^(n-1) для n=1 дорівнює 1

    cout << fixed << setprecision(15); // вивід з 15 знаками згідно методички

    while (true) {
        double znam = pow(sqrt(n * x), 3);
        u = (sign * p) / znam;

        // умова зупинки циклу згідно методички
        if (fabs(u) < e || fabs(u) > g) {
            break;
        }

        sum += u;
        cout << "n=" << n << " | u=" << u << " | sum=" << sum << endl;

        // готуємо змінні для наступного кроку
        n++;
        sign = -sign;
        p *= (3.0 * x - 1.0);

        if (n > 1000) break; // захист від зациклення при граничному x
    }

    cout << "Ostatochna suma = " << sum << endl;
    cout.unsetf(ios::fixed); // скидаємо формат виводу для меню
}
