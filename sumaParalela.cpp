#include <iostream>
#include <vector>
#include <random>
#include <omp.h>

using namespace std;

#define chunk 100
#define mostrar 10

void imprimeArreglo(float *d, int cuantos);

int main() {
    cout << "Sumando Arreglos en Paralelo!\n";

    int n;
    cout << "Cantidad de valores (ej: 1000): ";
    cin >> n;
    if (n <= 0) n = 1000;

    vector<float> a(n), b(n), c(n);
    int i;

    cout << "¿Llenar con valores aleatorios (1) o ingresar manualmente (2)? ";
    int opcion;
    cin >> opcion;

    if (opcion == 1) {
        random_device rd;
        mt19937 gen(rd());
        uniform_real_distribution<> dis(1, 100);
        for (i = 0; i < n; i++) {
            a[i] = dis(gen);
            b[i] = dis(gen);
        }
    } else {
        cout << "Ingrese los valores de a y b (par por par, " << n << " elementos):\n";
        for (i = 0; i < n; i++) {
            cout << "a[" << i << "] = ";
            cin >> a[i];
            cout << "b[" << i << "] = ";
            cin >> b[i];
        }
    }

    int pedazos = (chunk < n) ? chunk : n;

    #pragma omp parallel for shared(a, b, c, pedazos) private(i) schedule(static, pedazos)
    for (i = 0; i < n; i++) {
        c[i] = a[i] + b[i];
    }

    int ver = (mostrar < n) ? mostrar : n;
    cout << "Imprimiendo los primeros " << ver << " valores del arreglo a:\n";
    imprimeArreglo(a.data(), ver);
    cout << "Imprimiendo los primeros " << ver << " valores del arreglo b:\n";
    imprimeArreglo(b.data(), ver);
    cout << "Imprimiendo los primeros " << ver << " valores del arreglo c:\n";
    imprimeArreglo(c.data(), ver);

    return 0;
}

void imprimeArreglo(float *d, int cuantos) {
    for (int x = 0; x < cuantos; x++) {
        cout << d[x] << " - ";
    }
    cout << endl;
}
