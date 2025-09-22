#include <iostream>
#include <random>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    // Número de puntos aleatorios a generar
    long N = 1000000;
    
    // Contadores para puntos dentro y fuera del círculo
    int puntos_dentro_circulo = 0;
    int puntos_totales = 0;
    
    // Generador de números aleatorios
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double> dist(0.0, 1.0);
    
    cout << "Aproximación de π usando Integración Monte Carlo" << endl;
    cout << "=================================================" << endl;
    cout << "Cuadrado: [0,1] x [0,1], Área = 1" << endl;
    cout << "Cuarto de círculo: x² + y² ≤ 1, Área = π/4" << endl;
    cout << "Número de puntos: " << N << endl << endl;
    
    // Generar puntos aleatorios y verificar si están dentro del círculo
    for (int i = 0; i < N; i++) {
        double x = dist(gen);  // Coordenada x en [0,1]
        double y = dist(gen);  // Coordenada y en [0,1]
        
        // Verificar si el punto está dentro del cuarto de círculo
        if (x*x + y*y <= 1.0) {
            puntos_dentro_circulo++;
        }
        puntos_totales++;
        
        // Mostrar progreso cada 100,000 puntos
        if ((i + 1) % 100000 == 0) {
            double pi_aproximado = 4.0 * (double)puntos_dentro_circulo / (i + 1);
            cout << "Puntos: " << (i + 1) << ", π ≈ " << fixed << setprecision(6) 
                 << pi_aproximado << ", Error: " << abs(M_PI - pi_aproximado) << endl;
        }
    }
    
    // Calcular la aproximación final de π
    double razon = (double)puntos_dentro_circulo / puntos_totales;
    double pi_aproximado = 4.0 * razon;
    
    cout << endl << "RESULTADOS FINALES:" << endl;
    cout << "===================" << endl;
    cout << "Puntos dentro del círculo: " << puntos_dentro_circulo << endl;
    cout << "Puntos totales: " << puntos_totales << endl;
    cout << "Razón (área del cuarto de círculo): " << fixed << setprecision(6) << razon << endl;
    cout << "π aproximado = 4 × " << razon << " = " << pi_aproximado << endl;
    cout << "π real = " << M_PI << endl;
    cout << "Error absoluto: " << abs(M_PI - pi_aproximado) << endl;
    cout << "Error relativo: " << (abs(M_PI - pi_aproximado) / M_PI) * 100 << "%" << endl;
    
    return 0;
}
