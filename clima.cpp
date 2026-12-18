#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

const char* ARCH_ORD = "clima_ordenado.txt";

// ---------------------------------------------------------------------------
// BASE DE DATOS INCORPORADA (antes clima.txt): octubre 2026, Puno
// formato: fecha ciudad temperatura humedad precipitacion
// ---------------------------------------------------------------------------
const char* DATOS_CLIMA = R"(2026-10-01 Puno 1.5 48 0.0
2026-10-02 Puno 0.8 45 0.0
2026-10-03 Puno -1.2 40 0.0
2026-10-04 Puno -2.0 38 0.0
2026-10-05 Puno -0.5 42 0.0
2026-10-06 Puno 1.0 55 0.0
2026-10-07 Puno 2.4 60 1.2
2026-10-08 Puno 3.1 68 3.8
2026-10-09 Puno 2.8 72 5.5
2026-10-10 Puno 1.9 65 0.6
2026-10-11 Puno 0.4 50 0.0
2026-10-12 Puno -1.8 41 0.0
2026-10-13 Puno -3.1 36 0.0
2026-10-14 Puno -0.9 44 0.0
2026-10-15 Puno 1.2 52 0.0
2026-10-16 Puno 2.9 63 2.1
2026-10-17 Puno 3.6 74 6.4
2026-10-18 Puno 4.0 78 9.2
2026-10-19 Puno 3.3 70 4.7
2026-10-20 Puno 2.2 58 0.0
2026-10-21 Puno 0.6 49 0.0
2026-10-22 Puno -0.7 43 0.0
2026-10-23 Puno 1.7 56 0.3
2026-10-24 Puno 3.4 71 5.0
2026-10-25 Puno 4.2 80 11.6
2026-10-26 Puno 3.0 65 1.5
)";

struct Registro {
    char   fecha[11];
    char   ciudad[21];
    double temperatura;
    int    humedad;
    double precipitacion;
};

istream& leerRegistro(istream& in, Registro& r) {
    return in >> setw(sizeof(r.fecha))  >> r.fecha
              >> setw(sizeof(r.ciudad)) >> r.ciudad
              >> r.temperatura >> r.humedad >> r.precipitacion;
}

void escribirRegistro(ostream& out, const Registro& r) {
    out << r.fecha << ' ' << r.ciudad << ' '
        << fixed << setprecision(1) << r.temperatura << ' '
        << r.humedad << ' ' << r.precipitacion << '\n';
}

enum Campo { FECHA = 1, TEMP = 2, PREC = 3 };
Campo campoActual = FECHA;
long comparaciones = 0;

bool menor(const Registro& a, const Registro& b) {
    comparaciones++;
    switch (campoActual) {
        case TEMP: return a.temperatura < b.temperatura;
        case PREC: return a.precipitacion > b.precipitacion;
        default:   return strcmp(a.fecha, b.fecha) < 0;
    }
}

int busquedaSecuencial(const vector<Registro>& v, const string& f, long& cmp) {
    cmp = 0;
    for (size_t i = 0; i < v.size(); i++) {
        cmp++;
        if (f == v[i].fecha) return (int)i;
    }
    return -1;
}

int busquedaBinaria(const vector<Registro>& v, const string& f, long& cmp) {
    cmp = 0;
    int bajo = 0, alto = (int)v.size() - 1;
    while (bajo <= alto) {
        int medio = bajo + (alto - bajo) / 2;
        cmp++;
        int c = strcmp(v[medio].fecha, f.c_str());
        if (c == 0) return medio;
        if (c < 0) bajo = medio + 1;
        else       alto = medio - 1;
    }
    return -1;
}

void burbuja(vector<Registro>& v) {
    int n = (int)v.size();
    for (int i = 0; i < n - 1; i++) {
        bool hubo = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (menor(v[j + 1], v[j])) {
                swap(v[j], v[j + 1]);
                hubo = true;
            }
        }
        if (!hubo) break;
    }
}

void seleccion(vector<Registro>& v) {
    int n = (int)v.size();
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++)
            if (menor(v[j], v[m])) m = j;
        if (m != i) swap(v[i], v[m]);
    }
}

void insercion(vector<Registro>& v) {
    int n = (int)v.size();
    for (int i = 1; i < n; i++) {
        Registro clave = v[i];
        int j = i - 1;
        while (j >= 0 && menor(clave, v[j])) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = clave;
    }
}

void mezclar(vector<Registro>& v, vector<Registro>& aux, int ini, int med, int fin) {
    int i = ini, j = med + 1, k = ini;
    while (i <= med && j <= fin)
        aux[k++] = menor(v[j], v[i]) ? v[j++] : v[i++];
    while (i <= med) aux[k++] = v[i++];
    while (j <= fin) aux[k++] = v[j++];
    for (k = ini; k <= fin; k++) v[k] = aux[k];
}
void mezclaRec(vector<Registro>& v, vector<Registro>& aux, int ini, int fin) {
    if (ini >= fin) return;
    int med = (ini + fin) / 2;
    mezclaRec(v, aux, ini, med);
    mezclaRec(v, aux, med + 1, fin);
    mezclar(v, aux, ini, med, fin);
}
void mezcla(vector<Registro>& v) {
    if (v.size() < 2) return;
    vector<Registro> aux(v.size());
    mezclaRec(v, aux, 0, (int)v.size() - 1);
}

void rapidoRec(vector<Registro>& v, int bajo, int alto) {
    if (bajo >= alto) return;
    swap(v[(bajo + alto) / 2], v[alto]);
    Registro pivote = v[alto];
    int i = bajo;
    for (int j = bajo; j < alto; j++)
        if (menor(v[j], pivote)) { swap(v[i], v[j]); i++; }
    swap(v[i], v[alto]);
    rapidoRec(v, bajo, i - 1);
    rapidoRec(v, i + 1, alto);
}
void rapido(vector<Registro>& v) { rapidoRec(v, 0, (int)v.size() - 1); }

void stdSort(vector<Registro>& v) {
    sort(v.begin(), v.end(),
         [](const Registro& a, const Registro& b) { return menor(a, b); });
}
void stdStable(vector<Registro>& v) {
    stable_sort(v.begin(), v.end(),
         [](const Registro& a, const Registro& b) { return menor(a, b); });
}

typedef void (*Algoritmo)(vector<Registro>&);
struct Alg { const char* nombre; Algoritmo f; bool estable; };
const Alg ALGS[] = {
    {"burbuja",          burbuja,   true},
    {"seleccion",        seleccion, false},
    {"insercion",        insercion, true},
    {"mezcla",           mezcla,    true},
    {"rapido",           rapido,    false},
    {"std::sort",        stdSort,   false},
    {"std::stable_sort", stdStable, true}
};
const int NALG = 7;

struct Medida { long cmp; double ms; };
Medida medir(Algoritmo f, vector<Registro>& v) {
    comparaciones = 0;
    auto t0 = chrono::steady_clock::now();
    f(v);
    auto t1 = chrono::steady_clock::now();
    return { comparaciones, chrono::duration<double, milli>(t1 - t0).count() };
}

void limpiarEntrada() { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }

int pedirInt(const string& mensaje) {
    int x;
    cout << mensaje;
    while (!(cin >> x)) {
        if (cin.eof()) { cout << "\nFin de la entrada.\n"; exit(0); }
        limpiarEntrada();
        cout << "  Valor no valido. " << mensaje;
    }
    return x;
}

Campo pedirCampo() {
    cout << "  Ordenar por: 1) fecha  2) temperatura (mas fria primero)\n"
         << "               3) precipitacion (mas lluviosa primero)\n";
    int c = pedirInt("Campo: ");
    if (c < 1 || c > 3) { cout << "  Opcion no valida, se usa fecha.\n"; c = 1; }
    return (Campo)c;
}

const char* nombreCampo(Campo c) {
    return c == TEMP ? "temperatura (mas fria primero)"
         : c == PREC ? "precipitacion (mas lluviosa primero)" : "fecha";
}

void mostrarFilas(const vector<Registro>& v, size_t cuantas) {
    cout << "  pos  fecha       temp(C) hum(%) prec(mm)\n";
    for (size_t i = 0; i < v.size() && i < cuantas; i++) {
        cout << "  " << setw(3) << i + 1 << "  " << v[i].fecha << "  "
             << fixed << setprecision(1) << setw(7) << v[i].temperatura << ' '
             << setw(6) << v[i].humedad << ' ' << setw(8) << v[i].precipitacion << '\n';
    }
}

vector<Registro> datos;
string origen;

// Carga desde cualquier flujo (cadena incorporada) en el vector global.
bool cargarDesde(istream& in, const string& nombre) {
    vector<Registro> nuevo;
    Registro r;
    while (leerRegistro(in, r)) nuevo.push_back(r);
    campoActual = FECHA;
    if (!is_sorted(nuevo.begin(), nuevo.end(),
            [](const Registro& a, const Registro& b) { return strcmp(a.fecha, b.fecha) < 0; })) {
        stable_sort(nuevo.begin(), nuevo.end(),
            [](const Registro& a, const Registro& b) { return strcmp(a.fecha, b.fecha) < 0; });
        cout << "  (los datos no estaban en orden de fecha: se ordenaron al cargar)\n";
    }
    datos = nuevo;
    origen = nombre;
    cout << "  " << datos.size() << " registros cargados de " << nombre << ".\n";
    return true;
}

// Base 1: los 26 registros incorporados (octubre 2026).
bool cargarIncorporado() {
    istringstream in(DATOS_CLIMA);
    return cargarDesde(in, "datos incorporados");
}

// Base 2: 1000 registros simulados, generados en memoria (misma semilla fija).
void generarGrande(ostream& out) {
    unsigned long long s = 2026;
    auto azar = [&s]() {
        s = s * 6364136223846793005ULL + 1442695040888963407ULL;
        return (double)((s >> 33) % 10000) / 10000.0;
    };
    const double mediaMin[12] = {3, 3, 2.5, 1, -1, -4, -4.5, -3, -1, 0.5, 1.5, 2.5};
    const int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int a = 2023, m = 10, d = 1;
    for (int i = 0; i < 1000; i++) {
        Registro r;
        char tmp[40];
        snprintf(tmp, sizeof(tmp), "%04d-%02d-%02d", a, m, d);
        memcpy(r.fecha, tmp, 10);
        r.fecha[10] = '\0';
        strcpy(r.ciudad, "Puno");
        bool lluvia = (m == 12 || m <= 3);
        r.temperatura = (double)(long)((mediaMin[m - 1] + (azar() - 0.5) * 4) * 10) / 10.0;
        r.humedad = (int)((lluvia ? 75 : 45) + (azar() - 0.5) * 24);
        double p = lluvia ? 0.60 : (m == 4 || m == 10 || m == 11) ? 0.25 : 0.05;
        r.precipitacion = azar() < p ? (double)(long)((0.1 + azar() * azar() * 14) * 10) / 10.0 : 0.0;
        escribirRegistro(out, r);
        int dm = dias[m - 1] + ((m == 2 && (a % 4 == 0)) ? 1 : 0);
        if (++d > dm) { d = 1; if (++m > 12) { m = 1; a++; } }
    }
}

bool cargarSimulado() {
    ostringstream gen;
    generarGrande(gen);
    istringstream in(gen.str());
    return cargarDesde(in, "1000 registros SIMULADOS");
}

void opcionBuscar() {
    if (datos.empty()) { cout << "  Primero cargue datos (opcion 1 o 2).\n"; return; }
    string f;
    cout << "Fecha a buscar (AAAA-MM-DD): ";
    cin >> f;
    if (cin.eof()) exit(0);
    long c1, c2;
    int p1 = busquedaSecuencial(datos, f, c1);
    int p2 = busquedaBinaria(datos, f, c2);
    cout << "  Secuencial: " << (p1 >= 0 ? "encontrada" : "no existe")
         << " en " << c1 << " comparaciones\n"
         << "  Binaria:    " << (p2 >= 0 ? "encontrada" : "no existe")
         << " en " << c2 << " comparaciones\n";
    if (p2 >= 0) {
        const Registro& r = datos[p2];
        cout << fixed << setprecision(1)
             << "  -> " << r.fecha << " " << r.ciudad << "  temp " << r.temperatura
             << " C  hum " << r.humedad << " %  prec " << r.precipitacion << " mm\n";
    }
}

void opcionOrdenar() {
    if (datos.empty()) { cout << "  Primero cargue datos (opcion 1 o 2).\n"; return; }
    campoActual = pedirCampo();
    cout << "  Algoritmo:\n";
    for (int i = 0; i < NALG; i++) cout << "    " << i + 1 << ") " << ALGS[i].nombre << '\n';
    int a = pedirInt("Algoritmo: ");
    if (a < 1 || a > NALG) { cout << "  Opcion no valida.\n"; return; }
    vector<Registro> copia = datos;
    Medida m = medir(ALGS[a - 1].f, copia);
    cout << "  " << ALGS[a - 1].nombre << " ordeno " << copia.size()
         << " registros por " << nombreCampo(campoActual) << "\n"
         << "  comparaciones: " << m.cmp << "   tiempo: " << fixed << setprecision(3)
         << m.ms << " ms\n";
    mostrarFilas(copia, 5);
    campoActual = FECHA;
}

void opcionComparar() {
    if (datos.empty()) { cout << "  Primero cargue datos (opcion 1 o 2).\n"; return; }
    campoActual = pedirCampo();
    cout << "  " << datos.size() << " registros, por " << nombreCampo(campoActual) << "\n"
         << "  algoritmo          comparaciones   tiempo(ms)\n"
         << "  -----------------  -------------   ----------\n";
    for (int i = 0; i < NALG; i++) {
        vector<Registro> copia = datos;
        Medida m = medir(ALGS[i].f, copia);
        cout << "  " << left << setw(17) << ALGS[i].nombre << right
             << "  " << setw(13) << m.cmp << "   " << fixed << setprecision(3)
             << setw(10) << m.ms << '\n';
    }
    campoActual = FECHA;
}

void opcionEstabilidad() {
    if (datos.empty()) { cout << "  Primero cargue datos (opcion 1 o 2).\n"; return; }
    campoActual = PREC;
    cout << "  Orden por precipitacion; los empates (0.0 mm) deben quedar por fecha\n"
         << "  algoritmo          empates en orden   estable (teoria)\n"
         << "  -----------------  ----------------   ----------------\n";
    for (int i = 0; i < NALG; i++) {
        vector<Registro> copia = datos;
        ALGS[i].f(copia);
        bool conservado = true;
        for (size_t k = 0; k + 1 < copia.size(); k++)
            if (copia[k].precipitacion == copia[k + 1].precipitacion &&
                strcmp(copia[k].fecha, copia[k + 1].fecha) > 0)
                conservado = false;
        cout << "  " << left << setw(17) << ALGS[i].nombre << right
             << "  " << setw(16) << (conservado ? "si" : "NO")
             << "   " << setw(16) << (ALGS[i].estable ? "si" : "no") << '\n';
    }
    campoActual = FECHA;
}

void opcionGuardar() {
    if (datos.empty()) { cout << "  Primero cargue datos (opcion 1 o 2).\n"; return; }
    campoActual = pedirCampo();
    vector<Registro> copia = datos;
    stdStable(copia);
    ofstream out(ARCH_ORD);
    if (!out) { cout << "  No se pudo crear " << ARCH_ORD << ".\n"; campoActual = FECHA; return; }
    for (const Registro& r : copia) escribirRegistro(out, r);
    out.close();
    cout << "  " << copia.size() << " registros ordenados por " << nombreCampo(campoActual)
         << " guardados en " << ARCH_ORD << ".\n";
    campoActual = FECHA;
}

void mostrarMenu() {
    cout << "\n====== REGISTRO METEOROLOGICO - PUNO (Tema 2) ======\n"
         << " Datos en memoria: " << datos.size() << " registros"
         << (origen.empty() ? "" : " (" + origen + ")") << '\n'
         << " 1. Cargar los 26 registros incorporados (octubre 2026)\n"
         << " 2. Generar y cargar 1000 registros simulados\n"
         << " 3. Buscar una fecha: secuencial vs binaria\n"
         << " 4. Ordenar con un algoritmo y ver el ranking\n"
         << " 5. Comparar todos los algoritmos\n"
         << " 6. Estabilidad con empates de lluvia\n"
         << " 7. Ordenar y guardar en clima_ordenado.txt\n"
         << " 0. Salir\n"
         << "====================================================\n";
}

int main() {
    cargarIncorporado();
    int opcion;
    do {
        mostrarMenu();
        opcion = pedirInt("Opcion: ");
        cout << '\n';
        switch (opcion) {
            case 1: cargarIncorporado();                       break;
            case 2: cargarSimulado();                          break;
            case 3: opcionBuscar();                            break;
            case 4: opcionOrdenar();                           break;
            case 5: opcionComparar();                          break;
            case 6: opcionEstabilidad();                       break;
            case 7: opcionGuardar();                           break;
            case 0: cout << "Hasta luego.\n";                  break;
            default: cout << "Opcion no valida.\n";
        }
    } while (opcion != 0);
    return 0;
}
