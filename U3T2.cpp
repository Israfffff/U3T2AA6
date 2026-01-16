#include <iostream>
#include <vector>   
#include <algorithm>
#include <map>
#include <limits>
#include <iomanip>
using namespace std;
const int MAX_DAYS = 100;       // Capacidad máxima de días
// Funciones de validación
int validarEntero(string mensaje, int min, int max) {
    int valor;
    while (true) {
        cout << mensaje;
        cin >> valor;
        if (cin.fail() || valor < min || valor > max) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada inválida. Intente de nuevo." << endl;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }
    }
}
// Función para calcular la media
double calcularMedia(const vector<int>& datos) {
    if (datos.empty()) return 0.0;
    double suma = 0.0;
    for (int valor : datos) {
        suma += valor;
    }
    return suma / datos.size();
}
// Función para calcular la mediana
double calcularMediana(vector<int> datos) {
    if (datos.empty()) return 0.0;
    sort(datos.begin(), datos.end());
    size_t n = datos.size();
    if (n % 2 == 0) {
        return (datos[n / 2 - 1] + datos[n / 2]) / 2.0;
    } else {
        return datos[n / 2];
    }
}
// Función para calcular la moda
vector<int> calcularModa(const vector<int>& datos) {
    map<int, int> frecuencia;
    for (int valor : datos) {
        frecuencia[valor]++;
    }
    int maxFreq = 0;
    for (const auto& par : frecuencia) {
        if (par.second > maxFreq) {
            maxFreq = par.second;
        }
    }
    vector<int> modas;
    for (const auto& par : frecuencia) {
        if (par.second == maxFreq) {
            modas.push_back(par.first);
        }
    }
    return modas;
}
// Función para mostrar el menú
void mostrarMenu() {
    cout << "\n Sistema de Seguimiento de Actividad Física \n";
    cout << "1. Ingresar datos manualmente\n";
    cout << "2. Insertar registro en posición específica\n";
    cout << "3. Modificar registro en día específico\n";
    cout << "4. Buscar registro\n";
    cout << "5. Ordenar registros\n";
    cout << "6. Eliminar registro\n";
    cout << "7. Análisis estadístico\n";
    cout << "8. Salir\n";
    cout << "Seleccione una opción: ";
}
int main() {
    vector<int> pasosDiarios;
    vector<int> minutosActividad;
    vector<int> caloriasQuemadas; // Arreglo propuesto por el estudiante

    int opcion;
    do {
        mostrarMenu();
        opcion = validarEntero("", 1, 8);

        switch (opcion) {
            case 1: {
                if (pasosDiarios.size() >= MAX_DAYS) {
                    cout << "Capacidad máxima alcanzada." << endl;
                    break;
                }
                int pasos = validarEntero("Ingrese la cantidad de pasos diarios: ", 0, 100000);
                int minutos = validarEntero("Ingrese los minutos de actividad física: ", 0, 1440);
                int calorias = validarEntero("Ingrese las calorías quemadas: ", 0, 10000);
                pasosDiarios.push_back(pasos);
                minutosActividad.push_back(minutos);
                caloriasQuemadas.push_back(calorias);
                cout << "Datos ingresados correctamente." << endl;
                break;
            }
            case 2: {
                if (pasosDiarios.size() >= MAX_DAYS) {
                    cout << "Capacidad máxima alcanzada." << endl;
                    break;
                }
                int posicion = validarEntero("Ingrese la posición para insertar (0 a " + to_string(pasosDiarios.size()) + "): ", 0, pasosDiarios.size());
                int pasos = validarEntero("Ingrese la cantidad de pasos diarios: ", 0, 100000);
                int minutos = validarEntero("Ingrese los minutos de actividad física: ", 0, 1440);
                int calorias = validarEntero("Ingrese las calorías quemadas: ", 0, 10000);
                pasosDiarios.insert(pasosDiarios.begin() + posicion, pasos);
                minutosActividad.insert(minutosActividad.begin() + posicion, minutos);
                caloriasQuemadas.insert(caloriasQuemadas.begin() + posicion, calorias);
                cout << "Registro insertado correctamente." << endl;
                break;
            }
            case 3: {
                if (pasosDiarios.empty()) {
                    cout << "No hay registros para modificar." << endl;
                    break;
                }
                int dia = validarEntero("Ingrese el día a modificar (0 a " + to_string(pasosDiarios.size() - 1) + "): ", 0, pasosDiarios.size() - 1);
                int pasos = validarEntero("Ingrese la nueva cantidad de pasos diarios: ", 0, 100000);
                int minutos = validarEntero("Ingrese los nuevos minutos de actividad física: ", 0, 1440);
                int calorias = validarEntero("Ingrese las nuevas calorías quemadas: ", 0, 10000);
                pasosDiarios[dia] = pasos;
                minutosActividad[dia] = minutos;
                caloriasQuemadas[dia] = calorias;
                cout << "Registro modificado correctamente." << endl;
                break;
            }
            case 4: {
                if (pasosDiarios.empty()) {
                    cout << "No hay registros para buscar." << endl;
                    break;
                }
                int valorBuscar = validarEntero("Ingrese el valor a buscar en pasos diarios: ", 0, 100000);
                bool encontrado = false;
                for (size_t i = 0; i < pasosDiarios.size(); ++i) {
                    if (pasosDiarios[i] == valorBuscar) {
                        cout << "Valor encontrado en el día " << i << ": "
                             << "Pasos: " << pasosDiarios[i]
                             << ", Minutos: " << minutosActividad[i]
                             << ", Calorías: " << caloriasQuemadas[i] << endl;
                        encontrado = true;
                    }
                }
                if (!encontrado) {
                    cout << "Valor no encontrado." << endl;
                }
                break;
            }
            case 5: {
                if (pasosDiarios.empty()) {
                    cout << "No hay registros para ordenar." << endl;
                    break;
                }
                int orden = validarEntero("Seleccione el orden: 1. Ascendente 2. Descendente: ", 1, 2);
                auto comparar = (orden == 1) ? [](int a, int b) { return a < b; } : [](int a, int b) { return a > b; };
                vector<size_t> indices(pasosDiarios.size());
                for (size_t i = 0; i < indices.size(); ++i) indices[i] = i;
                sort(indices.begin(), indices.end(), [&](size_t a, size_t b) {
                    return comparar(pasosDiarios[a], pasosDiarios[b]);
                });
                vector<int> pasosOrdenados, minutosOrdenados, caloriasOrdenadas;
                for (size_t idx : indices) {
                    pasosOrdenados.push_back(pasosDiarios[idx]);
                    minutosOrdenados.push_back(minutosActividad[idx]);
                    caloriasOrdenadas.push_back(caloriasQuemadas[idx]);
                }
                pasosDiarios = pasosOrdenados;
                minutosActividad = minutosOrdenados;
                caloriasQuemadas = caloriasOrdenadas;
                cout << "Registros ordenados correctamente." << endl;
                break;
            }
            case 6: {
                if (pasosDiarios.empty()) {
                    cout << "No hay registros para eliminar." << endl;
                    break;
                }
                int dia = validarEntero("Ingrese el día a eliminar (0 a " + to_string(pasosDiarios.size() - 1) + "): ", 0, pasosDiarios.size() - 1);
                pasosDiarios.erase(pasosDiarios.begin() + dia);
                minutosActividad.erase(minutosActividad.begin() + dia);
                caloriasQuemadas.erase(caloriasQuemadas.begin() + dia);
                cout << "Registro eliminado correctamente." << endl;
                break;
            }
            case 7: {
                if (pasosDiarios.empty()) {
                    cout << "No hay registros para analizar." << endl;
                    break;
                }
                cout << fixed << setprecision(2);
                cout << "\n Análisis Estadístico \n";
                cout << "Pasos Diarios:\n";
                cout << "Media: " << calcularMedia(pasosDiarios) << endl;
                cout << "Mediana: " << calcularMediana(pasosDiarios) << endl;
                vector<int> modasPasos = calcularModa(pasosDiarios);
                cout << "Moda: ";
                for (int moda : modasPasos) cout << moda << " ";
                cout << endl;

                cout << "\nMinutos de Actividad:\n";
                cout << "Media: " << calcularMedia(minutosActividad) << endl;
                cout << "Mediana: " << calcularMediana(minutosActividad) << endl;
                vector<int> modasMinutos = calcularModa(minutosActividad);
                cout << "Moda: ";
                for (int moda : modasMinutos) cout << moda << " ";
                cout << endl;

                cout << "\nCalorías Quemadas:\n";
                cout << "Media: " << calcularMedia(caloriasQuemadas) << endl;
                cout << "Mediana: " << calcularMediana(caloriasQuemadas) << endl;
                vector<int> modasCalorias = calcularModa(caloriasQuemadas);
                cout << "Moda: ";
                for (int moda : modasCalorias) cout << moda << " ";
                cout << endl;
                break;
            }
            case 8:
                cout << "Saliendo del programa." << endl;
                break;
            default:
                cout << "Opción inválida. Intente de nuevo." << endl;
        }
    } while (opcion != 8);
    return 0;
}
    


