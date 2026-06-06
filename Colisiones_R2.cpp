#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <limits>
#include <locale.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846 
#endif
const float pi = M_PI; 
using namespace std;
// Función para truncar a 4 decimales (USADA EN R2)
float truncar4(float valor) {
    return floor(valor * 10000.0f) / 10000.0f;
}

// Configura el formato de salida a 4 decimales (USADA EN R3)
void set_output_format() {
    cout << fixed << setprecision(4);
}

// Limpia el buffer de entrada
void limpiar_buffer() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Función para entrada de enteros (base para obtenerEnteroConRango de R2)
int obtenerEnteroValido(const string& mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            if (cin.peek() == '\n' || cin.peek() == EOF || (cin.peek() != ' ' && cin.peek() != '\t')) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return valor;
            }
        }
        cout << " Entrada invalida. Por favor, ingrese un numero entero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Función para entrada de enteros con rango (USADA EN R2 y R3)
int leer_entero_en_rango(const string& prompt, int min, int max) {
    int valor;
    bool valido = false;
    do {
        // Se llama a obtenerEnteroValido para asegurar que es un número
        valor = obtenerEnteroValido(prompt);

        if (valor < min || valor > max) {
            cout << "Error: El valor debe estar entre " << min << " y " << max << " (inclusivo)." << endl;
        }
        else {
            valido = true;
        }
    } while (!valido);
    return valor;
}

// Función genérica para entrada de flotantes/otros (USADA EN R3)
template <typename T>
T leer_valor(const string& prompt) {
    T valor;
    cout << prompt;
    while (!(cin >> valor)) {
        cout << "Error: Entrada invalida. Por favor, ingrese un numero: ";
        cin.clear();
        limpiar_buffer();
    }
    limpiar_buffer();
    return valor;
}

// Función para entrada de flotantes (USADA EN R2)
float obtenerFlotanteValido(const string& mensaje) {
    float valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            if (cin.peek() == '\n' || cin.peek() == EOF || (cin.peek() != ' ' && cin.peek() != '\t')) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return valor;
            }
        }
        cout << " Entrada invalida. Por favor, ingrese un numero .\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Función para entrada de char (USADA EN R2)
char obtenerCharValido(const string& mensaje) {
    char valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }
        cout << " Entrada invalida. Intente de nuevo.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}




struct centros { float x, y, radio; };
struct pasosnav { float x, y, velocidad, trayectoriax, trayectoriay, angulo, trayecx, trayecy; };
struct cordenadasnav { float xg, yg, xc, yc, xr, yr, xt, yt; };
struct objeto { bool estatico; float x, y, radio; vector<pasosnav> pasos; vector<cordenadasnav> cord; };


struct sprite { float x, y, radio; float xo, yo; vector<objeto> naves; vector<centros> centrosColision; };

// Mostrar información de sprites y objetos (R2)
void mostrarnave(vector<sprite>& spr) {

    cout << "\n--- LISTA DE PROBLEMAS Y OBJETOS ASIGNADOS ---\n";

    for (size_t i = 0; i < spr.size(); i++) {

        cout << "Problema " << i + 1 << " (Plantilla Sprite: xo=" << spr[i].xo << ", yo=" << spr[i].yo << ", Ancho=" << spr[i].x << ", Alto=" << spr[i].y << ", Radio=" << spr[i].radio << "):\n";

        for (size_t j = 0; j < spr[i].naves.size(); j++) {
            cout << "  Objeto " << j + 1 << (spr[i].naves[j].estatico ? " (Estatico)" : " (No Estatico)") << endl;
            if (spr[i].naves[j].estatico) {
                cout << "    Pos -> x:" << spr[i].naves[j].x << ", y:" << spr[i].naves[j].y << ", radio:" << spr[i].naves[j].radio << endl;
            }
            else {
                for (size_t k = 0; k < spr[i].naves[j].pasos.size(); k++) {
                    cout << "    Paso " << k + 1 << " -> x:" << spr[i].naves[j].pasos[k].x
                        << ", y:" << spr[i].naves[j].pasos[k].y
                        << ", vel:" << spr[i].naves[j].pasos[k].velocidad << endl;
                }
            }
        }

        cout << "------------------------------------------\n";
    }
}

// Funciones de las Tablas (R2)
void tab1(vector<objeto>& naves, float xo, float yo, int id, int paso) {
    int numPaso = paso - 1;
    int idNave = id - 1;

    float trayectoriax = naves[idNave].pasos[numPaso].x * naves[idNave].pasos[numPaso].velocidad;
    float trayectoriay = naves[idNave].pasos[numPaso].y * naves[idNave].pasos[numPaso].velocidad;

    float angulo;
    if (trayectoriax == 0) {
        if (trayectoriay > 0) angulo = pi / 2.0f; 
        else if (trayectoriay < 0) angulo = -pi / 2.0f; 
        else angulo = 0;
    }
    else angulo = atan(trayectoriay / trayectoriax);

    if (numPaso == 0) {
        naves[idNave].pasos[numPaso].trayecx = xo + trayectoriax;
        naves[idNave].pasos[numPaso].trayecy = yo + trayectoriay;
    }
    else {
        naves[idNave].pasos[numPaso].trayecx = naves[idNave].pasos[numPaso - 1].trayecx + trayectoriax;
        naves[idNave].pasos[numPaso].trayecy = naves[idNave].pasos[numPaso - 1].trayecy + trayectoriay;
    }

    naves[idNave].pasos[numPaso].trayectoriax = trayectoriax;
    naves[idNave].pasos[numPaso].trayectoriay = trayectoriay;
    naves[idNave].pasos[numPaso].angulo = angulo;

    cout << "\n================================================================= \n";
    cout << "    TABLA 1: Trayectorias (Objeto " << id << ", Paso " << paso << ")\n";
    cout << "===================================================================\n";
    cout << left << setw(10) << "Paso"
        << setw(25) << "Vector (x, y)"
        << setw(25) << "Trayectoria (x, y)"
        << setw(25) << "Resultante (x, y)"
        << setw(15) << "Ángulo (grad)" << endl;
    cout << string(100, '-') << endl;

    ostringstream vec, tray, res;
    vec << "(" << truncar4(naves[idNave].pasos[numPaso].x) << ", " << truncar4(naves[idNave].pasos[numPaso].y) << ")";
    tray << "(" << truncar4(trayectoriax) << ", " << truncar4(trayectoriay) << ")";
    res << "(" << truncar4(naves[idNave].pasos[numPaso].trayecx) << ", " << truncar4(naves[idNave].pasos[numPaso].trayecy) << ")";

    cout << left << setw(10) << paso
        << setw(25) << vec.str()
        << setw(25) << tray.str()
        << setw(25) << res.str()
        << setw(15) << truncar4(angulo) * 180 / pi << endl;

    cout << string(100, '=') << "\n";
}

void tab2(objeto& obj, sprite& spr, int paso) {

    int numPaso = paso - 1;

    cout << "\n=================================================================\n";
    cout << "    TABLA 2: Coordenadas centradas y rotadas (Paso " << paso << ")\n";
    cout << "===================================================================\n";
    cout << left << setw(10) << "Centro"
        << setw(25) << "Trasladado (xc, yc)"
        << setw(25) << "Rotado (xr, yr)" << endl;
    cout << string(60, '-') << endl;


    for (size_t i = 0; i < spr.centrosColision.size(); i++) {
     
        float ctcx = spr.centrosColision[i].x - spr.x;
        
        float ctcy = spr.y - spr.centrosColision[i].y;
        float crx = cos(obj.pasos[numPaso].angulo) * ctcx - sin(obj.pasos[numPaso].angulo) * ctcy;
        float cry = sin(obj.pasos[numPaso].angulo) * ctcx + cos(obj.pasos[numPaso].angulo) * ctcy;

        obj.cord[i].xc = ctcx;
        obj.cord[i].yc = ctcy;
        obj.cord[i].xr = crx;
        obj.cord[i].yr = cry;

        ostringstream tras, rot;
        tras << "(" << truncar4(ctcx) << ", " << truncar4(ctcy) << ")";
        rot << "(" << truncar4(crx) << ", " << truncar4(cry) << ")";

        cout << left << setw(10) << i + 1
            << setw(25) << tras.str()
            << setw(25) << rot.str() << endl;
    }
    cout << string(60, '=') << "\n";
}

void tab3(objeto& obj, int paso) {

    int numPaso = paso - 1;

    cout << "\n================================================================================\n";
    cout << "    TABLA 3: Coordenadas trasladadas al punto de comparacion (Paso " << paso << ")\n";
    cout << "==================================================================================\n";
    cout << left << setw(10) << "Centro"
        << setw(30) << "Coordenadas finales (xt, yt)" << endl;
    cout << string(45, '-') << endl;

    for (size_t i = 0; i < obj.cord.size(); i++) {
        obj.cord[i].xt = obj.cord[i].xr + obj.pasos[numPaso].trayecx;
        obj.cord[i].yt = obj.cord[i].yr + obj.pasos[numPaso].trayecy;

        ostringstream fin;
        fin << "(" << truncar4(obj.cord[i].xt) << ", " << truncar4(obj.cord[i].yt) << ")";

        cout << left << setw(10) << i + 1
            << setw(30) << fin.str() << endl;
    }
    cout << string(45, '=') << "\n";
}



void compararColisiones(objeto& obj1, sprite& spr1, objeto& obj2, sprite& spr2,
    int s1_index, int o1_index, int s2_index, int o2_index, int paso) {

    float x1, y1, r1;
    float x2, y2, r2;


    bool hay_colision_detallada = false;

    // Objeto 1 (A)
    if (obj1.estatico) {
        x1 = obj1.x;
        y1 = obj1.y;
        r1 = obj1.radio;
    }
    else {
        x1 = obj1.pasos[paso - 1].trayecx;
        y1 = obj1.pasos[paso - 1].trayecy;
        r1 = spr1.radio;
    }

    // Objeto 2 (B)
    if (obj2.estatico) {
        x2 = obj2.x;
        y2 = obj2.y;
        r2 = obj2.radio;
    }
    else {
        x2 = obj2.pasos[paso - 1].trayecx;
        y2 = obj2.pasos[paso - 1].trayecy;
        r2 = spr2.radio;
    }

    // --- Cálculo de Colisión General ---
    float dx_general = x2 - x1;
    float dy_general = y2 - y1;
    float dist_general = sqrt(dx_general * dx_general + dy_general * dy_general);
    float suma_radios_general = r1 + r2;
    string resultado_general = (dist_general <= suma_radios_general) ? "**COLISION**" : "NO COLISION";



    cout << "\n============================================================================================================\n";
    cout << "                                  TABLA DE COMPARACIÓN DE COLISIONES\n";
    cout << "============================================================================================================\n";


    cout << "Paso a analizar: " << paso << "\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";
    cout << "Objeto 1 (A): Problema " << s1_index << ", Objeto " << o1_index << (obj1.estatico ? " (Estatico)" : " (No estatico)") << " | Posición: (" << truncar4(x1) << ", " << truncar4(y1) << ")" << "\n";
    cout << "Objeto 2 (B): Problema " << s2_index << ", Objeto " << o2_index << (obj2.estatico ? " (Estatico)" : " (No estatico)") << " | Posición: (" << truncar4(x2) << ", " << truncar4(y2) << ")" << "\n";
    cout << "------------------------------------------------------------------------------------------------------------\n";


    cout << "\n------ COLISIÓN GENERAL DE OBJETOS  ------\n";
    cout << left << setw(15) << "Radio Obj A"
        << setw(15) << "Radio Obj B"
        << setw(20) << "Distancia"
        << setw(20) << "Suma de Radios"
        << setw(25) << "Resultado General" << endl;
    cout << string(95, '-') << endl;

    cout << left << setw(15) << truncar4(r1)
        << setw(15) << truncar4(r2)
        << setw(20) << truncar4(dist_general)
        << setw(20) << truncar4(suma_radios_general)
        << setw(25) << resultado_general << endl;
    cout << string(95, '=') << "\n";



    if (!obj1.estatico && !obj2.estatico) {

        cout << "\n------ NAVE vs NAVE  ------\n";
        cout << left << setw(10) << "Centro A"
            << setw(10) << "Centro B"
            << setw(20) << "Distancia"
            << setw(20) << "Suma de Radios"
            << setw(15) << "Resultado" << endl;
        cout << string(75, '-') << endl;

       
        for (size_t c1 = 0; c1 < spr1.centrosColision.size(); c1++) {

            for (size_t c2 = 0; c2 < spr2.centrosColision.size(); c2++) {
                float dx = obj2.cord[c2].xt - obj1.cord[c1].xt;
                float dy = obj2.cord[c2].yt - obj1.cord[c1].yt;
                float distancia = sqrt(dx * dx + dy * dy);

              
                float sumaRadios = spr1.centrosColision[c1].radio + spr2.centrosColision[c2].radio;

                string resultado = (distancia <= sumaRadios ? "**COLISION**" : "NO COLISION");

                if (distancia <= sumaRadios) {
                    // Si hay colisión, activamos la bandera
                    hay_colision_detallada = true;
                }

                cout << left << setw(10) << c1 + 1
                    << setw(10) << c2 + 1
                    << setw(20) << truncar4(distancia)
                    << setw(20) << truncar4(sumaRadios)
                    << setw(15) << resultado << endl;
            }
        }
        cout << string(75, '=') << "\n";
    }
    else {

        objeto* nave = obj1.estatico ? &obj2 : &obj1;
        objeto* planeta = obj1.estatico ? &obj1 : &obj2;
        sprite* sprNave = obj1.estatico ? &spr2 : &spr1;

        cout << "\n------ NAVE vs PLANETA  ------\n";
        cout << left << setw(10) << "Centro"
            << setw(20) << "Distancia"
            << setw(20) << "Suma de Radios"
            << setw(15) << "Resultado" << endl;
        cout << string(65, '-') << endl;


        for (size_t c = 0; c < sprNave->centrosColision.size(); c++) {
            float dx = nave->cord[c].xt - planeta->x;
            float dy = nave->cord[c].yt - planeta->y;
            float distancia = sqrt(dx * dx + dy * dy);

        
            float sumaRadios = sprNave->centrosColision[c].radio + planeta->radio;

            string resultado = (distancia <= sumaRadios ? "**COLISION**" : "NO COLISION");

            if (distancia <= sumaRadios) {

                hay_colision_detallada = true;
            }

            cout << left << setw(10) << c + 1
                << setw(20) << truncar4(distancia)
                << setw(20) << truncar4(sumaRadios)
                << setw(15) << resultado << endl;
        }
        cout << string(65, '=') << "\n";
    }


    cout << "\n======================================================================================\n";
    if (hay_colision_detallada) {
        cout << "** CONCLUSION: COLISION DETECTADA **\n";
        cout << "    Se encontro al menos un par de centros de colision con superposicion de radios.\n";
    }
    else {
        cout << "** CONCLUSION: NO HAY COLISION DETECTADA **\n";
        cout << "    Ningun par de centros de colision presento superposicion de radios.\n";
    }
    cout << "======================================================================================\n";
}


void run_r2_program() {
    vector<sprite> spr;
    int numsprites, op;
    set_output_format();
    cout << "\n**INICIANDO MODULO R2: Calculadora de Colisiones en 2D**" << endl;

    cout << "\n------------------------------------------------------------\n";
    cout << "  NOTA IMPORTANTE sobre la relación entre PROBLEMAS y SPRITES:\n";
    cout << "  Cada PROBLEMA que ingrese definira una plantilla (SPRITE) unica.\n";
    cout << "  Los OBJETOS en movimiento (No estaticos) de este PROBLEMA \n";
    cout << "  utilizaran esa plantilla (geometria y centros de colision).\n";
    cout << "------------------------------------------------------------\n";

    numsprites = obtenerEnteroValido("Ingrese cuantos problemas va a ingresar: ");
    while (numsprites <= 0) {
        cout << " La cantidad de Problemas debe ser mayor a 0. Intente de nuevo.\n";

        numsprites = obtenerEnteroValido("Ingrese cuantos problemas va a ingresar: ");
    }
    spr.resize(numsprites);

    for (size_t i = 0; i < numsprites; i++) {
        cout << "\n========================\n";
        cout << "        PROBLEMA " << i + 1 << "\n";
        cout << "========================\n";
        cout << "(A continuacion, definira la Plantilla Sprite que usaran los objetos moviles de este Problema.)\n";
        float ancho, alto;

        ancho = obtenerFlotanteValido("Ingrese ancho del sprite: ");
        while (ancho <= 0) {
            cout << " El ancho debe ser positivo. Intente de nuevo.\n";
            ancho = obtenerFlotanteValido("Ingrese ancho del sprite: ");
        }
        alto = obtenerFlotanteValido("Ingrese alto del sprite: ");
        while (alto <= 0) {
            cout << " El alto debe ser positivo. Intente de nuevo.\n";
            alto = obtenerFlotanteValido("Ingrese alto del sprite: ");
        }

        spr[i].x = ancho / 2; spr[i].y = alto / 2;
        spr[i].radio = sqrt(spr[i].x * spr[i].x + spr[i].y * spr[i].y);

        int centrosn;
        centrosn = obtenerEnteroValido("Cantidad de centros de colision del sprite: ");
        while (centrosn < 0) {
            cout << " La cantidad de centros no puede ser negativa. Intente de nuevo.\n";
            centrosn = obtenerEnteroValido("Cantidad de centros de colision: ");
        }
      
        spr[i].centrosColision.resize(centrosn);
        for (size_t c = 0; c < centrosn; c++) {
            cout << "\n  Centro " << c + 1 << ":\n";
            spr[i].centrosColision[c].x = obtenerFlotanteValido("    Ingrese coordenada X: ");
            spr[i].centrosColision[c].y = obtenerFlotanteValido("    Ingrese coordenada Y: ");
            spr[i].centrosColision[c].radio = obtenerFlotanteValido("    Ingrese radio: ");
            while (spr[i].centrosColision[c].radio < 0) {
                cout << " El radio no puede ser negativo. Intente de nuevo.\n";
     
                spr[i].centrosColision[c].radio = obtenerFlotanteValido("    Ingrese radio: ");
            }
        }

        cout << "\nIngrese coordenadas de la esquina superior del sprite:\n";
        spr[i].xo = obtenerFlotanteValido("  xo: ");
        spr[i].yo = obtenerFlotanteValido("  yo: ");

        int navesn;

        navesn = obtenerEnteroValido("Cantidad de objetos que va a ingresar en el Problema (Los objetos en movimiento usarán el sprite definido anteriormente): ");
        while (navesn <= 0) {
            cout << " La cantidad de objetos debe ser mayor a 0. Intente de nuevo.\n";

            navesn = obtenerEnteroValido("Cantidad de objetos dentro del Problema: ");
        }
        spr[i].naves.resize(navesn);

        for (size_t j = 0; j < navesn; j++) {
            cout << "\n--- Objeto " << j + 1 << " ---\n";
            char tipo;
            tipo = obtenerCharValido("¿Es estatico? (s/n): ");
            while (tipo != 's' && tipo != 'S' && tipo != 'n' && tipo != 'N') {
                cout << " Opción inválida. Ingrese 's' o 'n'.\n";
                tipo = obtenerCharValido("¿Es estatico? (s/n): ");
            }
            spr[i].naves[j].estatico = (tipo == 's' || tipo == 'S');

            if (spr[i].naves[j].estatico) {
                cout << "Ingrese posicion del objeto:\n";
                spr[i].naves[j].x = obtenerFlotanteValido("  x: ");
                spr[i].naves[j].y = obtenerFlotanteValido("  y: ");
                spr[i].naves[j].radio = obtenerFlotanteValido("  radio: ");
                while (spr[i].naves[j].radio < 0) {
                    cout << " El radio no puede ser negativo. Intente de nuevo.\n";
                    spr[i].naves[j].radio = obtenerFlotanteValido("  radio: ");
                }
                spr[i].naves[j].cord.resize(centrosn);
            }
            else {
                int pasos;
                pasos = obtenerEnteroValido("Cantidad de pasos de movimiento: ");
                while (pasos <= 0) {
                    cout << " La cantidad de pasos debe ser mayor a 0. Intente de nuevo.\n";
                    pasos = obtenerEnteroValido("Cantidad de pasos de movimiento: ");
                }
                spr[i].naves[j].pasos.resize(pasos);
                spr[i].naves[j].cord.resize(centrosn);

                for (int k = 0; k < pasos; k++) {
                    cout << "-------------------TRAYECTORIAS----------------------";
                    cout << "\n  Paso " << k + 1 << ":\n";
                    spr[i].naves[j].pasos[k].x = obtenerFlotanteValido("    Vector movimiento X: ");
                    spr[i].naves[j].pasos[k].y = obtenerFlotanteValido("    Vector movimiento Y: ");
                    spr[i].naves[j].pasos[k].velocidad = obtenerFlotanteValido("    Velocidad: ");
                    while (spr[i].naves[j].pasos[k].velocidad < 0) {
                        cout << " La velocidad no puede ser negativa. Intente de nuevo.\n";
                        spr[i].naves[j].pasos[k].velocidad = obtenerFlotanteValido("    Velocidad: ");
                    }
                }
            }
        }
    }


    // --- Menu R2 ---
    do {
        cout << "\n========================\n";
        cout << "        MENU R2\n";
        cout << "========================\n";

        cout << "1. Analizar un paso especifico entre 2 naves o 1 nave y un planeta" << endl;
        cout << "2. Analizar todos los pasos de una nave y otra nave o 1 nave y un planeta" << endl;
        cout << "3. Analizar todos los pasos de todas las naves o contra nave de referencia" << endl;
        cout << "4. Mostrar Problemas y Objetos disponibles" << endl;
        cout << "5. Regresar al Menu General" << endl;
        op = leer_entero_en_rango("Seleccione una opcion: ", 1, 5);

        switch (op) {
        case 1: {
            mostrarnave(spr);
            int s1, o1, s2, o2, paso;


            s1 = leer_entero_en_rango("Seleccione el Problema del Objeto A: ", 1, numsprites);
            o1 = leer_entero_en_rango("Seleccione Objeto A dentro del Problema: ", 1, spr[s1 - 1].naves.size());
            s2 = leer_entero_en_rango("Seleccione el Problema del Objeto B: ", 1, numsprites);
            o2 = leer_entero_en_rango("Seleccione Objeto B dentro del Problema: ", 1, spr[s2 - 1].naves.size());

            objeto& obj1 = spr[s1 - 1].naves[o1 - 1];
            objeto& obj2 = spr[s2 - 1].naves[o2 - 1];

            int pasosMax1 = obj1.estatico ? 1 : obj1.pasos.size();
            int pasosMax2 = obj2.estatico ? 1 : obj2.pasos.size();
            int max_paso_posible = max(pasosMax1, pasosMax2);

            paso = leer_entero_en_rango("Paso a analizar: ", 1, max_paso_posible);


            cout << "\n--- Iniciando cálculo acumulativo... (Calculando pasos previos) ---\n";

            for (int p = 1; p <= paso; p++) {
                // Objeto 1 (A)
                if (!obj1.estatico && p <= obj1.pasos.size()) {
                    tab1(spr[s1 - 1].naves, spr[s1 - 1].xo, spr[s1 - 1].yo, o1, p);
                    tab2(obj1, spr[s1 - 1], p);
                    tab3(obj1, p);
                }

                // Objeto 2 (B)
                if (!obj2.estatico && p <= obj2.pasos.size()) {
                    tab1(spr[s2 - 1].naves, spr[s2 - 1].xo, spr[s2 - 1].yo, o2, p);
                    tab2(obj2, spr[s2 - 1], p);
                    tab3(obj2, p);
                }


                if (p < paso) {

                    system("cls");
                }
            }



            cout << "\n\n=======================================================\n";
            cout << "     MOSTRANDO TABLAS Y COMPARACIÓN DEL PASO " << paso << " SELECCIONADO \n";
            cout << "     (Cálculo acumulativo completado) \n";
            cout << "=======================================================\n";


            if (!obj1.estatico && paso <= obj1.pasos.size()) {
                tab1(spr[s1 - 1].naves, spr[s1 - 1].xo, spr[s1 - 1].yo, o1, paso);
                tab2(obj1, spr[s1 - 1], paso);
                tab3(obj1, paso);
            }
            if (!obj2.estatico && paso <= obj2.pasos.size()) {
                tab1(spr[s2 - 1].naves, spr[s2 - 1].xo, spr[s2 - 1].yo, o2, paso);
                tab2(obj2, spr[s2 - 1], paso);
                tab3(obj2, paso);
            }


            compararColisiones(obj1, spr[s1 - 1], obj2, spr[s2 - 1], s1, o1, s2, o2, paso);

            break;
        }
        case 2: {
            mostrarnave(spr);
            int s1, o1, s2, o2;

            s1 = leer_entero_en_rango("Seleccione el Problema del Objeto A: ", 1, numsprites);
            o1 = leer_entero_en_rango("Seleccione Objeto A dentro del Problema: ", 1, spr[s1 - 1].naves.size());

            s2 = leer_entero_en_rango("Seleccione el Problema del Objeto B: ", 1, numsprites);
            o2 = leer_entero_en_rango("Seleccione Objeto B dentro del Problema: ", 1, spr[s2 - 1].naves.size());
            objeto& obj1 = spr[s1 - 1].naves[o1 - 1];
            objeto& obj2 = spr[s2 - 1].naves[o2 - 1];

            int totalPasos = obj1.estatico ? 1 : obj1.pasos.size();
            int totalPasosComp = obj2.estatico ? 1 : obj2.pasos.size();

            int pasosMax = max(totalPasos, totalPasosComp);

            for (int paso = 1; paso <= pasosMax; paso++) {
                cout << "\n--- Inicio de Cálculos para Paso " << paso << " ---\n";

                if (!obj1.estatico && paso <= obj1.pasos.size()) {
                    tab1(spr[s1 - 1].naves, spr[s1 - 1].xo, spr[s1 - 1].yo, o1, paso);
                    tab2(obj1, spr[s1 - 1], paso);
                    tab3(obj1, paso);
                }

                if (!obj2.estatico && paso <= obj2.pasos.size()) {
                    tab1(spr[s2 - 1].naves, spr[s2 - 1].xo, spr[s2 - 1].yo, o2, paso);
                    tab2(obj2, spr[s2 - 1], paso);
                    tab3(obj2, paso);
                }

                compararColisiones(obj1, spr[s1 - 1], obj2, spr[s2 - 1], s1, o1, s2, o2, paso);
            }
            break;
        }


        case 3: {
            mostrarnave(spr);
            int sRef, oRef;
            sRef = leer_entero_en_rango("Seleccione Problema de referencia (0 para comparar todas las naves): ", 0, numsprites);

            if (sRef == 0) {
                // Comparar todas las naves entre sí
                for (size_t i = 0; i < spr.size(); i++) {
                    for (size_t j = 0; j < spr[i].naves.size(); j++) {
                        objeto& obj1 = spr[i].naves[j];
                        int pasos1 = obj1.estatico ? 1 : obj1.pasos.size();

                        for (size_t m = i; m < spr.size(); m++) {
                            size_t startN = (m == i) ? j + 1 : 0;
                            for (size_t n = startN; n < spr[m].naves.size(); n++) {
                                objeto& obj2 = spr[m].naves[n];
                                int pasos2 = obj2.estatico ? 1 : obj2.pasos.size();
                                int pasosMax = max(pasos1, pasos2);

                                cout << "\n========================================================\n";
                                cout << "     COMPARANDO PROBLEMA " << i + 1 << " OBJETO " << j + 1
                                    << " VS PROBLEMA " << m + 1 << " OBJETO " << n + 1 << "\n";
                                cout << "========================================================\n";


                                for (int p = 1; p <= pasosMax; p++) {
                                    if (!obj1.estatico && p <= obj1.pasos.size()) {
                                        tab1(spr[i].naves, spr[i].xo, spr[i].yo, j + 1, p);
                                        tab2(obj1, spr[i], p);
                                        tab3(obj1, p);
                                    }
                                    if (!obj2.estatico && p <= obj2.pasos.size()) {
                                        tab1(spr[m].naves, spr[m].xo, spr[m].yo, n + 1, p);
                                        tab2(obj2, spr[m], p);
                                        tab3(obj2, p);
                                    }
                                    compararColisiones(obj1, spr[i], obj2, spr[m], i + 1, j + 1, m + 1, n + 1, p);
                                }
                            }
                        }
                    }
                }
            }
            else {

                oRef = leer_entero_en_rango("Seleccione Objeto de referencia dentro del problema: ", 1, spr[sRef - 1].naves.size());
                objeto& objRef = spr[sRef - 1].naves[oRef - 1];

                for (size_t i = 0; i < spr.size(); i++) {
                    for (size_t j = 0; j < spr[i].naves.size(); j++) {
                        if (i == sRef - 1 && j == oRef - 1) continue;
                        objeto& objComp = spr[i].naves[j];

                        int pasosRef = objRef.estatico ? 1 : objRef.pasos.size();
                        int pasosComp = objComp.estatico ? 1 : objComp.pasos.size();
                        int pasosMax = max(pasosRef, pasosComp);

                        cout << "\n========================================================\n";
                        cout << "     COMPARANDO PROBLEMA " << sRef << " OBJETO " << oRef
                            << " VS PROBLEMA " << i + 1 << " OBJETO " << j + 1 << "\n";
                        cout << "========================================================\n";


                        for (int p = 1; p <= pasosMax; p++) {
                            if (!objRef.estatico && p <= objRef.pasos.size()) {
                                tab1(spr[sRef - 1].naves, spr[sRef - 1].xo, spr[sRef - 1].yo, oRef, p);
                                tab2(objRef, spr[sRef - 1], p);
                                tab3(objRef, p);
                            }

                            if (!objComp.estatico && p <= objComp.pasos.size()) {
                                tab1(spr[i].naves, spr[i].xo, spr[i].yo, j + 1, p);
                                tab2(objComp, spr[i], p);
                                tab3(objComp, p);
                            }

                            compararColisiones(objRef, spr[sRef - 1], objComp, spr[i], sRef, oRef, i + 1, j + 1, p);
                        }
                    }
                }
            }

            break;
        }


        case 4:
            mostrarnave(spr);
            break;

        case 5:
            cout << "\nRegresando al Menu General...\n";
            break;

        default:
            cout << "Opcion invalida, intente de nuevo.\n";
        }

    } while (op != 5);
}

// --- Estructuras R3 ---
struct resultados {
    float a, b, c, D, tpos, tneg;
};
struct Esfera {
    bool origen;
    float x, y, z, r;
    resultados res;
};
struct Disparo {
    float sx, sy, sz;
    float vx, vy, vz;
};
struct r3 {
    vector<Esfera> esferas;
    vector<Disparo> disparos;
};

// Funciones de Lógica R3
void calculos(r3& casos, int numdisparo, int numesfera) {

    set_output_format();

    float a, b, c, D;
    float t, xfinal, yfinal, zfinal, array[2];

    int indiceDisparo = numdisparo - 1;
    int indiceEsfera = numesfera - 1;

    float Cx = casos.esferas[indiceEsfera].x;
    float Cy = casos.esferas[indiceEsfera].y;
    float Cz = casos.esferas[indiceEsfera].z;

    float Lx = casos.disparos[indiceDisparo].sx - Cx;
    float Ly = casos.disparos[indiceDisparo].sy - Cy;
    float Lz = casos.disparos[indiceDisparo].sz - Cz;

    float Vx = casos.disparos[indiceDisparo].vx;
    float Vy = casos.disparos[indiceDisparo].vy;
    float Vz = casos.disparos[indiceDisparo].vz;

    float Radio = casos.esferas[indiceEsfera].r;

    a = Vx * Vx + Vy * Vy + Vz * Vz;
    b = 2.0f * (Vx * Lx + Vy * Ly + Vz * Lz);
    c = (Lx * Lx + Ly * Ly + Lz * Lz) - (Radio * Radio);

    casos.esferas[indiceEsfera].res.a = a;
    casos.esferas[indiceEsfera].res.b = b;
    casos.esferas[indiceEsfera].res.c = c;

    D = b * b - 4.0f * a * c;
    casos.esferas[indiceEsfera].res.D = D;

    const int ANCHO_COL = 15;

    cout << "\n---------------------------------------------------" << endl;
    cout << "Disparo " << numdisparo << " vs Esfera " << numesfera << endl;
    cout << "---------------------------------------------------" << endl;
    cout << "Coeficientes de la Ecuacion Cuadratica (at^2 + bt + c = 0):" << endl;

    cout << fixed << setprecision(4);
    cout << setw(ANCHO_COL) << right << "A"
        << setw(ANCHO_COL) << right << "B"
        << setw(ANCHO_COL) << right << "C"
        << setw(ANCHO_COL) << right << "D" << endl;


    cout << string(ANCHO_COL * 4, '-') << endl;

    cout << setw(ANCHO_COL) << right << a
        << setw(ANCHO_COL) << right << b
        << setw(ANCHO_COL) << right << c
        << setw(ANCHO_COL) << right << D << endl;

    cout << string(ANCHO_COL * 4, '-') << endl;
    cout << "---------------------------------------------------" << endl;

    if (D < 0.0f) {
        cout << "Resultado: No hay colision (D < 0)" << endl;
    }
    else {
        float sqrtD = sqrt(D);
        float tpos = (-b + sqrtD) / (2.0f * a);
        float tneg = (-b - sqrtD) / (2.0f * a);

        casos.esferas[indiceEsfera].res.tpos = tpos;
        casos.esferas[indiceEsfera].res.tneg = tneg;

        array[0] = tpos;
        array[1] = tneg;

        cout << "Tiempos Calculados: t_pos=" << tpos << ", t_neg=" << tneg << endl;
        cout << "---------------------------------------------------" << endl;
        cout << "Puntos de Colision Validos (t >= 0):" << endl;
        cout << left << setw(8) << "Tiempo" << setw(10) << "Colision" << setw(10) << "X" << setw(10) << "Y" << setw(10) << "Z" << endl;

        bool colision_valida = false;
        for (size_t i = 0; i < 2; i++)
        {
            t = array[i];

            if (t >= 0.0f) {
                xfinal = Lx + Vx * t;
                yfinal = Ly + Vy * t;
                zfinal = Lz + Vz * t;

                xfinal += Cx;
                yfinal += Cy;
                zfinal += Cz;

                cout << left << setw(8) << t << setw(10) << "Si" << setw(10) << xfinal << setw(10) << yfinal << setw(10) << zfinal << endl;
                colision_valida = true;
            }
            else {
                cout << left << setw(8) << t << setw(10) << "No (Pasado)" << endl;
            }
        }
        if (!colision_valida) {
            cout << "Resultado: No hay colision valida en el futuro (t < 0 para ambos)." << endl;
        }
        else {
            cout << "Resultado: Colision(es) detectada(s)." << endl;
        }
    }
    cout << "---------------------------------------------------" << endl;
}

void imprimir(r3& casos) {

    set_output_format();

    cout << "\n=========================================================================" << endl;
    cout << "ESFERAS INGRESADAS" << endl;
    cout << "=========================================================================" << endl;
    cout << left << setw(8) << "Esfera" << setw(10) << "X (Centro)" << setw(10) << "Y (Centro)" << setw(10) << "Z (Centro)" << setw(8) << "Radio" << endl;
    cout << string(46, '-') << endl;

    for (size_t i = 0; i < casos.esferas.size(); i++)
    {
        cout << left << setw(8) << (i + 1)
            << setw(10) << casos.esferas[i].x
            << setw(10) << casos.esferas[i].y
            << setw(10) << casos.esferas[i].z
            << setw(8) << casos.esferas[i].r << endl;
    }

    cout << "\n====================================================================================================" << endl;
    cout << "DISPAROS INGRESADOS" << endl;
    cout << "====================================================================================================" << endl;
    cout << left << setw(8) << "Disparo" << setw(10) << "SX (Pos)" << setw(10) << "SY (Pos)" << setw(10) << "SZ (Pos)" << setw(10) << "VX (Vel)" << setw(10) << "VY (Vel)" << setw(10) << "VZ (Vel)" << endl;
    cout << string(68, '-') << endl;

    for (size_t i = 0; i < casos.disparos.size(); i++)
    {
        cout << left << setw(8) << (i + 1)
            << setw(10) << casos.disparos[i].sx
            << setw(10) << casos.disparos[i].sy
            << setw(10) << casos.disparos[i].sz
            << setw(10) << casos.disparos[i].vx
            << setw(10) << casos.disparos[i].vy
            << setw(10) << casos.disparos[i].vz << endl;
    }
    cout << "====================================================================================================" << endl;
}


void run_r3_program() {
    r3 casos;
    int numEsferas, numDisparos;
    int opcionMenu, origen;
    int numDisparoSeleccionado, numEsferaSeleccionada;
    set_output_format();

    cout << "\n**INICIANDO MODULO R3: Colisiones de Disparos contra Esferas en 3D**" << endl;

    // --- ENTRADA DE ESFERAS ---
    numEsferas = leer_entero_en_rango("\nCuantas esferas va a ingresar? (Min 0): ", 0, numeric_limits<int>::max());
    casos.esferas.resize(numEsferas);

    for (size_t i = 0; i < numEsferas; i++)
    {
        cout << "\n--- Ingresa los datos de la esfera " << i + 1 << " ---" << endl;
        origen = leer_entero_en_rango("La esfera esta en el origen? (1=si / 2=no): ", 1, 2);

        if (origen == 1) {
            casos.esferas[i].x = 0.0f;
            casos.esferas[i].y = 0.0f;
            casos.esferas[i].z = 0.0f;
        }
        else {
            casos.esferas[i].x = leer_valor<float>("Posicion x: ");
            casos.esferas[i].y = leer_valor<float>("Posicion y: ");
            casos.esferas[i].z = leer_valor<float>("Posicion z: ");
        }

        float radio;
        do {
            radio = leer_valor<float>("Radio: ");
            if (radio <= 0.0f) {
                cout << "Error: El radio debe ser un valor positivo." << endl;
            }
        } while (radio <= 0.0f);
        casos.esferas[i].r = radio;
    }

    // --- ENTRADA DE DISPAROS ---
    numDisparos = leer_entero_en_rango("\nCuantos disparos va a ingresar? (Min 0): ", 0, numeric_limits<int>::max());
    casos.disparos.resize(numDisparos);

    for (size_t i = 0; i < numDisparos; i++)
    {
        cout << "\n--- Ingresa los datos del disparo " << i + 1 << " ---" << endl;
        casos.disparos[i].sx = leer_valor<float>("Posicion inicial x (sx): ");
        casos.disparos[i].sy = leer_valor<float>("Posicion inicial y (sy): ");
        casos.disparos[i].sz = leer_valor<float>("Posicion inicial z (sz): ");
        casos.disparos[i].vx = leer_valor<float>("Vector de velocidad x (vx): ");
        casos.disparos[i].vy = leer_valor<float>("Vector de velocidad y (vy): ");
        casos.disparos[i].vz = leer_valor<float>("Vector de velocidad z (vz): ");
    }

    // --- MENU DE CALCULOS ---
    if (numEsferas == 0 || numDisparos == 0) {
        cout << "\nNo hay suficientes datos (0 esferas o 0 disparos) para realizar calculos en R3." << endl;
        return;
    }

    do {
        cout << "\n\n--- MENU DE COMPARACION R3 ---" << endl;
        cout << "1. Comparar un Disparo contra una Esfera." << endl;
        cout << "2. Comparar TODOS los Disparos contra una Esfera." << endl;
        cout << "3. Comparar TODOS los Disparos contra TODAS las Esferas." << endl;
        cout << "4. Regresar al Menu Principal General" << endl;
        opcionMenu = leer_entero_en_rango("Seleccione una opcion: ", 1, 4);

        switch (opcionMenu) {
        case 1:
            imprimir(casos);
            numDisparoSeleccionado = leer_entero_en_rango("Ingrese el numero de Disparo (1 a " + to_string(numDisparos) + "): ", 1, numDisparos);
            numEsferaSeleccionada = leer_entero_en_rango("Ingrese el numero de Esfera (1 a " + to_string(numEsferas) + "): ", 1, numEsferas);
            calculos(casos, numDisparoSeleccionado, numEsferaSeleccionada);
            break;

        case 2:
            imprimir(casos);
            numEsferaSeleccionada = leer_entero_en_rango("Ingrese el numero de Esfera a comparar (1 a " + to_string(numEsferas) + "): ", 1, numEsferas);
            for (int d = 1; d <= numDisparos; d++) {
                calculos(casos, d, numEsferaSeleccionada);
            }
            break;

        case 3:
            imprimir(casos);
            cout << "\nIniciando calculo de TODOS los Disparos contra TODAS las Esferas..." << endl;
            for (int e = 1; e <= numEsferas; e++) {
                for (int d = 1; d <= numDisparos; d++) {
                    calculos(casos, d, e);
                }
            }
            break;

        case 4:
            break;

        default:
            cout << "Error: Opcion de menu no valida." << endl;
            break;
        }
    } while (opcionMenu != 4);

    cout << "\nSaliendo del Modulo R3.\n";
}




int main() {
    setlocale(LC_ALL, "");
    int opcion_general;
    set_output_format();

    cout << "**BIENVENIDO a la Calculadora Unificada de Colisiones R2 y R3 **" << endl;

    do {
        cout << "\n\n=== MENU PRINCIPAL GENERAL ===" << endl;
        cout << "1. Iniciar Calculos en R2 (2D)" << endl;
        cout << "2. Iniciar Calculos en R3 (3D)" << endl;
        cout << "3. Salir del Programa" << endl;
        opcion_general = leer_entero_en_rango("Seleccione una opcion: ", 1, 3);

        switch (opcion_general) {
        case 1:
            run_r2_program();
            break;
        case 2:
            run_r3_program();
            break;
        case 3:
            cout << "\nPrograma finalizado. ¡Hasta pronto!\n";
            break;
        }
    } while (opcion_general != 3);

    return 0;
}