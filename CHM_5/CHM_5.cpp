#include <iostream>
#include <cmath>
using namespace std;


double f(double x) {
    return (x  * x  * x * x );
}

double f2(double x, double y) {
    return sin(x) + cos(y);
}

double trapezoid(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = 0;

    sum += f(a) / 2.0;
    sum += f(b) / 2.0;

    for (int i = 1; i < n; i++)
        sum += f(a + i * h);

    return sum * h;
}


double simpson(double a, double b, int n) {
    if (n % 2 == 1) n++; 

    double h = (b - a) / n;
    double sum = f(a) + f(b);

    for (int i = 1; i < n; i++) {
        double x = a + i * h;
        if (i % 2 == 0)
            sum += 2 * f(x);
        else
            sum += 4 * f(x);
    }
    return sum * h / 3.0;
}




double trapezoid_runge(double a, double b, double eps, int& n_out) {
    int n = 4;
    double I1 = trapezoid(a, b, n);
    double I2;

    while (true) {
        n *= 2;
        I2 = trapezoid(a, b, n);

        if (fabs(I1 - I2) <= eps * 3.0)
            break;

        I1 = I2;
    }

    n_out = n;
    return I2;
}


double simpson_runge(double a, double b, double eps, int& n_out) {
    int n = 4;
    double I1 = simpson(a, b, n);
    double I2;

    while (true) {
        n *= 2;
        I2 = simpson(a, b, n);

        if (fabs(I1 - I2) <= eps * 15.0)
            break;

        I1 = I2;
    }

    n_out = n;
    return I2;
}


int w(int i, int n) {
    if (i == 0 || i == n) return 1;
    if (i % 2 == 1) return 4;
    return 2;
}

double simpson2D(double ax, double bx, double ay, double by, int nx, int ny) {
    if (nx % 2 == 1) nx++;
    if (ny % 2 == 1) ny++;

    double hx = (bx - ax) / nx;
    double hy = (by - ay) / ny;

    double sum = 0;

    for (int i = 0; i <= nx; i++) {
        double x = ax + i * hx;
        int wx = w(i, nx);

        for (int j = 0; j <= ny; j++) {
            double y = ay + j * hy;
            int wy = w(j, ny);

            sum += wx * wy * f2(x, y);
        }
    }

    return sum * hx * hy / 9.0;
}




int main() {
    const double eps = 1e-5;
    while (true) {
        cout << "choose option:\n";
        cout << "1.trapezoid\n";
        cout << "2.simpson 1arg\n";
        cout << "3.simpson 2arg\n";
        cout << "4.close app\n";
        cout << "answer:";

        int c;
        cin >> c;

        if (c == 1) {
            double a, b;
            cout << "enter a b: ";
            cin >> a >> b;

            int n;
            double res = trapezoid_runge(a, b, eps, n);

            cout << "\nResult: \n";
            cout << "Integral value = " << res << endl;
            cout << "n = " << n << endl;
        }

        if (c == 2) {
            double a, b;
            cout << "enter a b: ";
            cin >> a >> b;

            int n;
            double res = simpson_runge(a, b, eps, n);

            cout << "\nResult: \n";
            cout << "Integral value= " << res << endl;
            cout << "n = " << n << endl;
        }

        if (c == 3) {
            double ax, bx, ay, by;
            int nx, ny;

            cout << "enter ax bx : ";
            cin >> ax >> bx;

            cout << "enter ay by: ";
            cin >> ay >> by;

            cout << "enter nx ny (must be even): ";
            cin >> nx >> ny;

            double res = simpson2D(ax, bx, ay, by, nx, ny);

            cout << "Integral value = " << res << endl;
        }

        if (c == 0) break;
    }

    return 0;
}
