// ============================================================
// Programación I (EID1007) - Proyecto 2: Sistemas con menú
// Proyecto C: Food Truck ITSE - sistema de pedidos
// Profesor: Jahir Agudo
// Integrantes: Ariel Navas, Alan Pinzón, Saúl Martínez, [Integrante 4]
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ---------- Constantes ----------
const double ITBMS = 0.07;                  // [CONST] impuesto 7%
const int NUM_PROD = 9;                     // [CONST]
const int MAX_CANT = 10;                    // [CONST] máximo por línea
const int MAX_LINEAS = 20;                  // [CONST] líneas por factura
const string CUPON_VALIDO = "ITSE2026";     // [CONST]
const string NOMBRES[NUM_PROD] = {
    "Hamburguesa", "Hot dog", "Empanadas",
    "Refresco", "Jugo natural", "Agua",
    "Brownie", "Helado", "Flan"};
const double PRECIOS[NUM_PROD] = {          // [CONST] precios de cada producto
    4.50, 3.00, 2.50,
    1.50, 2.00, 1.00,
    2.50, 2.00, 2.25};

// ---------- Funciones de entrada ----------
// Pide un entero y lo repite hasta que sea número y esté en rango.
int leerEntero(const string& mensaje, int minimo, int maximo) {
    int valor;
    cout << mensaje;
    cin >> valor;
    while (cin.fail() || valor < minimo || valor > maximo) {   // [VALIDACION] tipo y rango
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Eso no es un número. ";
        } else {
            cin.ignore(1000, '\n');
            cout << "Fuera de rango (" << minimo << " a " << maximo << "). ";
        }
        cout << mensaje;
        cin >> valor;
    }
    cin.ignore(1000, '\n');
    return valor;
}

// Pide s/n y lo repite hasta que la respuesta sea válida.
char leerSN(const string& mensaje) {
    char r;
    cout << mensaje;
    cin >> r;
    cin.ignore(1000, '\n');
    while (!(r == 's' || r == 'S' || r == 'n' || r == 'N')) {  // [VALIDACION] s/n
        cout << "Responda s o n: ";
        cin >> r;
        cin.ignore(1000, '\n');
    }
    if (r == 's' || r == 'S') return 's';
    return 'n';
}

// ---------- Pantallas informativas ----------
void mostrarMenuPrecios() {
    cout << "\n--- MENÚ Y PRECIOS ---" << endl;
    cout << "COMIDAS:" << endl;
    for (int i = 0; i < 3; i++)
        cout << "  " << i + 1 << ") " << left << setw(14) << NOMBRES[i] << "$" << fixed << setprecision(2) << PRECIOS[i] << endl;
    cout << "BEBIDAS:" << endl;
    for (int i = 3; i < 6; i++)
        cout << "  " << i - 2 << ") " << left << setw(14) << NOMBRES[i] << "$" << fixed << setprecision(2) << PRECIOS[i] << endl;
    cout << "POSTRES:" << endl;
    for (int i = 6; i < 9; i++)
        cout << "  " << i - 5 << ") " << left << setw(14) << NOMBRES[i] << "$" << fixed << setprecision(2) << PRECIOS[i] << endl;
}

void mostrarExistencias(const int existencias[]) {
    cout << "\n--- EXISTENCIAS ---" << endl;
    for (int i = 0; i < NUM_PROD; i++) {
        cout << left << setw(14) << NOMBRES[i] << right << setw(4) << existencias[i];
        if (existencias[i] == 0) cout << "  (AGOTADO)";
        cout << endl;
    }
}

int main() {
    // ---------- Variables ----------
    int existencias[NUM_PROD] = {10, 10, 10, 10, 10, 10, 10, 10, 10};   // [EXTRA-2]
    int vendidas[NUM_PROD] = {0, 0, 0, 0, 0, 0, 0, 0, 0};             // [CONTADOR] por producto
    int pedidosAtendidos = 0;          // [CONTADOR]
    double ventasDia = 0;              // [ACUMULADOR]
    double itbmsCobrado = 0;           // [ACUMULADOR]
    double descuentosOtorgados = 0;    // [ACUMULADOR]
    double propinasDia = 0;            // [ACUMULADOR]
    bool cuponUsado = false;           // [EXTRA-3] el cupón vale una sola vez
    int opcion;

    cout << "=== FOOD TRUCK ITSE ===" << endl;

    do {   // [DO-WHILE] menú principal
        cout << "\n1) Nuevo pedido  2) Ver menú y precios  3) Ver existencias" << endl;
        cout << "4) Ventas del día  5) Reabastecer producto  0) Cerrar caja" << endl;
        opcion = leerEntero("Elija una opción: ", 0, 5);

        switch (opcion) {   // [SWITCH]
        case 1: {
            // ---------- NUEVO PEDIDO ----------
            int personas = leerEntero("¿Cuántas personas ordenan? (1 a 10): ", 1, 10);

            for (int persona = 1; persona <= personas; persona++) {   // [FOR] pedido grupal
                cout << "\n===== Persona " << persona << " de " << personas << " =====" << endl;

                int lineaProd[MAX_LINEAS];
                int lineaCant[MAX_LINEAS];
                int numLineas = 0;
                double subtotal = 0;
                char otro;

                do {   // [DO-WHILE] agregar otro producto
                    int categoria = leerEntero("Categoría: 1) Comidas 2) Bebidas 3) Postres  Elige: ", 1, 3);
                    int idx = 0;   // posición del producto elegido

                    switch (categoria) {   // [SWITCH] anidado: categoría
                    case 1: {
                        cout << "1) Hamburguesa $4.50  2) Hot dog $3.00  3) Empanadas $2.50" << endl;
                        int prod = leerEntero("Producto: ", 1, 3);
                        switch (prod) {   // [SWITCH] anidado: producto
                        case 1: idx = 0; break;
                        case 2: idx = 1; break;
                        case 3: idx = 2; break;
                        default: break;
                        }
                        break;
                    }
                    case 2: {
                        cout << "1) Refresco $1.50  2) Jugo natural $2.00  3) Agua $1.00" << endl;
                        int prod = leerEntero("Producto: ", 1, 3);
                        switch (prod) {
                        case 1: idx = 3; break;
                        case 2: idx = 4; break;
                        case 3: idx = 5; break;
                        default: break;
                        }
                        break;
                    }
                    case 3: {
                        cout << "1) Brownie $2.50  2) Helado $2.00  3) Flan $2.25" << endl;
                        int prod = leerEntero("Producto: ", 1, 3);
                        switch (prod) {
                        case 1: idx = 6; break;
                        case 2: idx = 7; break;
                        case 3: idx = 8; break;
                        default: break;
                        }
                        break;
                    }
                    default:
                        cout << "Categoría inválida" << endl;
                    }

                    bool hayExistencias = existencias[idx] > 0;
                    if (!hayExistencias) {   // [LOGICOS] !
                        cout << NOMBRES[idx] << " está agotado. Elija otro producto." << endl;
                    } else {
                        int cantidad;
                        cout << "Cantidad (1 a " << MAX_CANT << ", hay " << existencias[idx] << " disponibles): ";
                        cin >> cantidad;
                        // [WHILE] pedir la cantidad mientras sea inválida
                        while (cin.fail() || cantidad < 1 || cantidad > MAX_CANT || cantidad > existencias[idx]) {   // [LOGICOS] ||
                            if (cin.fail()) {   // [VALIDACION] tipo
                                cin.clear();
                                cin.ignore(1000, '\n');
                                cout << "Escriba un número. ";
                            } else {
                                cin.ignore(1000, '\n');
                                if (cantidad > existencias[idx])
                                    cout << "No hay suficientes existencias (quedan " << existencias[idx] << "). ";
                                else
                                    cout << "La cantidad debe estar entre 1 y " << MAX_CANT << ". ";
                            }
                            cout << "Cantidad: ";
                            cin >> cantidad;
                        }
                        cin.ignore(1000, '\n');

                        lineaProd[numLineas] = idx;
                        lineaCant[numLineas] = cantidad;
                        numLineas++;
                        existencias[idx] -= cantidad;   // [EXTRA-2] baja el inventario
                        vendidas[idx] += cantidad;      // [CONTADOR] unidades por producto
                        subtotal += PRECIOS[idx] * cantidad;
                        cout << "Agregado: " << cantidad << " x " << NOMBRES[idx] << endl;
                    }

                    if (numLineas < MAX_LINEAS)
                        otro = leerSN("¿Desea agregar otro producto? (s/n): ");
                    else {
                        cout << "Se alcanzó el máximo de líneas por factura." << endl;
                        otro = 'n';
                    }
                } while (otro == 's');

                if (numLineas == 0) {   // no compró nada
                    cout << "Pedido sin productos, no se genera factura." << endl;
                    continue;           // salta a la siguiente persona
                }

                // ---------- Descuentos ----------
                double porcentaje = 0;
                if (subtotal < 10) {            // [IF-ELSE-IF] descuento por subtotal
                    porcentaje = 0;
                } else if (subtotal < 20) {
                    porcentaje = 0.05;
                } else {
                    porcentaje = 0.10;
                }

                char resp = leerSN("¿Es estudiante? (s/n): ");
                bool esEstudiante = (resp == 's');
                if (esEstudiante && subtotal >= 5) {   // [LOGICOS] &&
                    porcentaje += 0.05;
                    cout << "Descuento estudiantil aplicado (+5%)." << endl;
                }

                // [EXTRA-3] cupón de descuento (una sola vez)
                string cupon;
                cout << "Cupón (escriba 0 si no tiene): ";
                cin >> cupon;
                cin.ignore(1000, '\n');
                if (cupon == CUPON_VALIDO && !cuponUsado) {
                    porcentaje += 0.10;
                    cuponUsado = true;
                    cout << "Cupón aplicado (+10%)." << endl;
                } else if (cupon == CUPON_VALIDO && cuponUsado) {
                    cout << "Ese cupón ya fue usado." << endl;
                } else if (cupon != "0") {
                    cout << "Cupón no válido." << endl;
                }

                double descuento = subtotal * porcentaje;
                double baseImponible = subtotal - descuento;
                double itbms = baseImponible * ITBMS;

                // [EXTRA-3] propina opcional 0%, 5% o 10%
                int propinaPct = leerEntero("Propina (0, 5 o 10 %): ", 0, 10);
                while (propinaPct != 0 && propinaPct != 5 && propinaPct != 10) {   // [VALIDACION]
                    cout << "Solo se acepta 0, 5 o 10. ";
                    propinaPct = leerEntero("Propina (0, 5 o 10 %): ", 0, 10);
                }
                double propina = baseImponible * propinaPct / 100.0;
                double total = baseImponible + itbms + propina;

                // ---------- Factura ----------
                // [EXTRA-1] columnas alineadas con <iomanip>
                cout << "\n------ FACTURA (Persona " << persona << ") ------" << endl;
                cout << left << setw(14) << "Producto" << right << setw(5) << "Cant"
                     << setw(9) << "Precio" << setw(9) << "Total" << endl;
                for (int i = 0; i < numLineas; i++) {
                    int p = lineaProd[i];
                    cout << left << setw(14) << NOMBRES[p] << right << setw(5) << lineaCant[i]
                         << setw(9) << fixed << setprecision(2) << PRECIOS[p]
                         << setw(9) << PRECIOS[p] * lineaCant[i] << endl;
                }
                cout << "Subtotal:        $" << fixed << setprecision(2) << subtotal << endl;
                cout << "Descuento (" << (int)(porcentaje * 100 + 0.5) << "%):  -$" << descuento << endl;
                cout << "ITBMS (7%):      $" << itbms << endl;
                cout << "Propina (" << propinaPct << "%):    $" << propina << endl;
                cout << "TOTAL A PAGAR:   $" << total << endl;

                // ---------- Acumuladores ----------
                pedidosAtendidos++;                // [CONTADOR]
                ventasDia += baseImponible + itbms;   // [ACUMULADOR]
                itbmsCobrado += itbms;             // [ACUMULADOR]
                descuentosOtorgados += descuento;  // [ACUMULADOR]
                propinasDia += propina;            // [ACUMULADOR]
            }
            break;
        }
        case 2:
            mostrarMenuPrecios();
            break;
        case 3:
            mostrarExistencias(existencias);
            break;
        case 4:
            cout << "\n--- VENTAS DEL DÍA (hasta ahora) ---" << endl;
            cout << "Pedidos atendidos: " << pedidosAtendidos << endl;
            cout << "Total vendido:     $" << fixed << setprecision(2) << ventasDia << endl;
            break;
        case 5: {
            // [EXTRA-2] reabastecer
            mostrarExistencias(existencias);
            int numero = leerEntero("Producto a reabastecer (1 a 9, ver orden de la lista): ", 1, NUM_PROD);
            int unidades = leerEntero("Unidades a agregar (1 a 50): ", 1, 50);
            existencias[numero - 1] += unidades;
            cout << NOMBRES[numero - 1] << " ahora tiene " << existencias[numero - 1] << " unidades." << endl;
            break;
        }
        case 0:
            // [RESUMEN] cierre de caja
            cout << "\n===== CIERRE DE CAJA =====" << endl;
            cout << "Pedidos atendidos:   " << pedidosAtendidos << endl;
            cout << "Total vendido:       $" << fixed << setprecision(2) << ventasDia << endl;
            cout << "ITBMS cobrado:       $" << itbmsCobrado << endl;
            cout << "Descuentos:          $" << descuentosOtorgados << endl;
            cout << "Propinas recibidas:  $" << propinasDia << endl;
            {
                int mejor = 0;
                for (int i = 1; i < NUM_PROD; i++) {   // [FOR] busca el más vendido
                    if (vendidas[i] > vendidas[mejor]) {
                        mejor = i;
                    }
                }
                if (vendidas[mejor] > 0)
                    cout << "Más vendido:         " << NOMBRES[mejor] << " (" << vendidas[mejor] << " unidades)" << endl;
                else
                    cout << "Más vendido:         ninguno (no hubo ventas)" << endl;
            }
            cout << "Hasta mañana." << endl;
            break;
        default:
            cout << "Opción inválida" << endl;
        }
    } while (opcion != 0);

    return 0;
}
