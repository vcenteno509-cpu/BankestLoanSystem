
/*
========================================================
AUTOR: Victor Centeno Perez.

Fecha: 16/06/2026

PROYECTO 1 - Sistema de Gestión de Préstamos - BANKEST
CURSO: Introduccion a la Programacion
DESCRIPCION: Este programa permite administrar solicitudes de préstamos
personales mediante un sistema de menú. El usuario puede:

* 1. Registrar los datos del solicitante.
* 2. Registrar una solicitud de préstamo.
* 3. Realizar el estudio del préstamo.
* 4. Generar un reporte de pagos con tabla de amortización.
* 5. Salir del sistema.

El programa valida los datos ingresados, calcula la cuota
mensual utilizando la fórmula de amortización francesa,
genera un identificador único para cada préstamo y muestra
el estado de aprobación o rechazo según las condiciones
establecidas.

Herramientas utilizadas:
* - Variables globales.
* - Funciones definidas por el usuario.
* - Estructuras de control (if, switch, do-while, for).
* - Manejo de cadenas de texto.
* - Formato de salida con iomanip.
========================================================
*/

#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
#include <ctime>
#include <conio.h>
#include <cctype>

using namespace std;

//===================== CONSTANTES =====================//
const string USER = "admin";
const string PASS = "7777";

//===================== VARIABLES GLOBALES =====================//

// Datos solicitante
string identificacion = "";
string nombreCompleto = "";
string correo = "";
string telefono = "";
string direccion = "";
double salarioMensual = 0;

// Datos prestamo
double montoPrestamo = 0;
double tasaAnual = 0;
double cuotaMensual = 0;
int plazoMeses = 0;

string fechaPrestamo = "";
string idPrestamo = "";

// Estados
bool solicitanteRegistrado = false;
bool prestamoRegistrado = false;
bool estudioRealizado = false;
bool prestamoAprobado = false;

// Consecutivo
int consecutivo = 10;

//===================== FUNCIONES =====================//

// Limpia pantalla
void limpiar()
{
    system("cls");
}

// Pausa del sistema
void pausa()
{
    cout << "\nPresione una tecla para continuar...";
    getch();
}

// Valida que una cadena solo tenga numeros
bool soloNumeros(string texto)
{
    for(int i = 0; i < texto.length(); i++)
    {
        if(!isdigit(texto[i]))
        {
            return false;
        }
    }

    return true;
}

// Obtiene la fecha actual del sistema
string obtenerFecha()
{
    time_t t = time(0);
    tm *fecha = localtime(&t);

    int dia = fecha->tm_mday;
    int mes = fecha->tm_mon + 1;
    int anio = fecha->tm_year + 1900;

    string resultado = "";

    if(dia < 10)
    {
        resultado += "0";
    }

    resultado += to_string(dia) + "/";

    if(mes < 10)
    {
        resultado += "0";
    }

    resultado += to_string(mes) + "/";
    resultado += to_string(anio);

    return resultado;
}

// Genera ID unico del prestamo
string generarID()
{
    time_t t = time(0);
    tm *fecha = localtime(&t);

    int anio = fecha->tm_year + 1900;

    string codigo = "BK-";

    if(consecutivo < 10000)
    {
        codigo += "0";
    }

    codigo += to_string(consecutivo);
    codigo += "-" + to_string(anio);

    consecutivo++;

    return codigo;
}

// Captura password ocultando caracteres
string capturarPassword()
{
    char caracter;
    string password = "";

    while(true)
    {
        caracter = getch();

        if(caracter == 13)
        {
            break;
        }

        if(caracter == 8)
        {
            if(password.length() > 0)
            {
                password.pop_back();
                cout << "\b \b";
            }
        }
        else
        {
            password += caracter;
            cout << "*";
        }
    }

    return password;
}

//===================== LOGIN =====================//
// Función encargada de validar el acceso al sistema.
// Permite hasta tres intentos utilizando usuario y
// contraseña predefinidos.


bool login()
{
    string usuario;
    string password;

    int intentos = 0;

    while(intentos < 3)
    {
        limpiar();

        cout << "=============================================\n";
        cout << "              BANKEST LOGIN\n";
        cout << "=============================================\n\n";

        cout << "Usuario: ";
        cin >> usuario;

        cout << "Contrasena: ";
        password = capturarPassword();

        if(usuario == USER && password == PASS)
        {
            cout << "\n\nAcceso concedido correctamente.\n";
            pausa();
            return true;
        }
        else
        {
            intentos++;

            cout << "\n\nDatos invalidos, intente de nuevo\n";
            cout << "Intentos fallidos acumulados: " << intentos << endl;

            pausa();
        }
    }

    cout << "\nCantidad maxima de intentos alcanzada.\n";

    return false;
}

//===================== OPCION 1 =====================//

void datosSolicitante()
{
    limpiar();

    cout << "=============================================\n";
    cout << "         REGISTRO DEL SOLICITANTE\n";
    cout << "=============================================\n\n";

    do
    {
        cout << "Identificacion (9 digitos): ";
        cin >> identificacion;

        if(identificacion.length() != 9 || !soloNumeros(identificacion))
        {
            cout << "\nDatos invalidos, intente de nuevo\n\n";
        }

    }while(identificacion.length() != 9 || !soloNumeros(identificacion));

    cin.ignore();

    do
    {
        cout << "Nombre completo: ";
        getline(cin, nombreCompleto);

        if(nombreCompleto.empty())
        {
            cout << "\nDatos invalidos, intente de nuevo\n\n";
        }

    }while(nombreCompleto.empty());

    do
    {
        cout << "Correo electronico: ";
        getline(cin, correo);

        if(correo.empty())
        {
            cout << "\nDatos invalidos, intente de nuevo\n\n";
        }

    }while(correo.empty());

    do
    {
        cout << "Telefono (8 digitos): ";
        cin >> telefono;

        if(telefono.length() != 8 || !soloNumeros(telefono))
        {
            cout << "\nDatos invalidos, intente de nuevo\n\n";
        }

    }while(telefono.length() != 8 || !soloNumeros(telefono));

    cin.ignore();

    do
    {
        cout << "Direccion (Provincia y Canton): ";
        getline(cin, direccion);

        if(direccion.empty())
        {
            cout << "\nDatos invalidos, intente de nuevo\n\n";
        }

    }while(direccion.empty());

    do
    {
        cout << "Salario mensual CRC: ";
        cin >> salarioMensual;

        if(cin.fail() || salarioMensual <= 0)
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "\nDatos invalidos, intente de nuevo\n\n";
        }

    }while(cin.fail() || salarioMensual <= 0);

    solicitanteRegistrado = true;

    cout << fixed << setprecision(2);

    cout << "\n=============================================\n";
    cout << "Datos capturados correctamente\n";
    cout << "=============================================\n";

    pausa();
}

//===================== OPCION 2 =====================//

void solicitarPrestamo()
{
    limpiar();

    if(!solicitanteRegistrado)
    {
        cout << "Debe ingresar primero la informacion del solicitante\n";
        pausa();
        return;
    }

    cout << "=============================================\n";
    cout << "           SOLICITAR PRESTAMO\n";
    cout << "=============================================\n\n";

    cout << "Solicitante    : " << nombreCompleto << endl;
    cout << "Identificacion : " << identificacion << endl;

    do
    {
        cout << "\nMonto del prestamo CRC: ";
        cin >> montoPrestamo;

        if(cin.fail() || montoPrestamo <= 0)
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "\nDatos invalidos, intente de nuevo\n";
        }

    }while(cin.fail() || montoPrestamo <= 0);

    do
    {
        cout << "Tasa interes anual (%): ";
        cin >> tasaAnual;

        if(cin.fail() || tasaAnual < 0 || tasaAnual >= 100)
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "\nDatos invalidos, intente de nuevo\n";
        }

    }while(cin.fail() || tasaAnual < 0 || tasaAnual >= 100);

    int opcionPlazo;

    do
    {
        cout << "\nSeleccione plazo del prestamo\n";
        cout << "1. 12 meses\n";
        cout << "2. 24 meses\n";
        cout << "3. 36 meses\n";
        cout << "Opcion: ";

        cin >> opcionPlazo;

        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            opcionPlazo = 0;
        }

        switch(opcionPlazo)
        {
            case 1:
                plazoMeses = 12;
                break;

            case 2:
                plazoMeses = 24;
                break;

            case 3:
                plazoMeses = 36;
                break;

            default:
                cout << "\nOpcion invalida, vuelva a intentarlo\n";
        }

    }while(opcionPlazo < 1 || opcionPlazo > 3);

    fechaPrestamo = obtenerFecha();
    idPrestamo = generarID();

    cout << "\n=============================================\n";
    cout << "Fecha de registro : " << fechaPrestamo << endl;
    cout << "ID Prestamo       : " << idPrestamo << endl;
    cout << "=============================================\n";

    prestamoRegistrado = true;

    pausa();
}

//===================== OPCION 3 =====================//
// Realiza el estudio crediticio del solicitante.
// Verifica si el monto solicitado no supera el 50%
// del salario mensual y calcula la cuota mensual.

void realizarEstudio()
{
    limpiar();

    if(!solicitanteRegistrado)
    {
        cout << "Debe ingresar primero la informacion del solicitante\n";
        pausa();
        return;
    }

    if(!prestamoRegistrado)
    {
        cout << "Debe completar la solicitud del prestamo\n";
        pausa();
        return;
    }

    cout << "=============================================\n";
    cout << "            ESTUDIO DEL PRESTAMO\n";
    cout << "=============================================\n\n";

    double limite = salarioMensual * 0.50;

    if(montoPrestamo > limite)
    {
        prestamoAprobado = false;
        estudioRealizado = true;

        cout << "Prestamo denegado\n";

        pausa();
        return;
    }

    prestamoAprobado = true;

    double tasaMensual = (tasaAnual / 100.0) / 12.0;

    if(tasaMensual > 0)
    {
        cuotaMensual = montoPrestamo *
        (tasaMensual /
        (1 - pow(1 + tasaMensual, -plazoMeses)));
    }
    else
    {
        cuotaMensual = montoPrestamo / plazoMeses;
    }

    cout << fixed << setprecision(2);

    cout << "\n=============================================\n";
    cout << "         RESULTADO DEL ESTUDIO\n";
    cout << "=============================================\n";

    cout << fixed << setprecision(2);

    cout << "Monto solicitado : " << montoPrestamo << endl;
    cout << "Estado           : APROBADO" << endl;
    cout << "Plazo prestamo   : " << plazoMeses << " meses" << endl;
    cout << "Tasa interes     : " << tasaAnual << "% anual" << endl;
    cout << "Cuota mensual    : CRC " << cuotaMensual << endl;
    char respuesta;

    do
    {
        cout << "\nDesea aceptar el prestamo? (S/N): ";
        cin >> respuesta;

        respuesta = toupper(respuesta);

        if(respuesta != 'S' && respuesta != 'N')
        {
            cout << "Respuesta invalida\n";
        }

    }while(respuesta != 'S' && respuesta != 'N');

    if(respuesta == 'S')
    {
        cout << "\nVer reporte y volver al menu\n";
    }

    estudioRealizado = true;

    pausa();
}

//===================== OPCION 4 =====================//
// Genera el reporte de pagos mostrando la tabla de
// amortización con cuota, interés, amortización y saldo.


void reportePagos()
{
    limpiar();

    if(!estudioRealizado)
    {
        cout << "Debe realizar primero el estudio del prestamo\n";
        pausa();
        return;
    }

    cout << fixed << setprecision(2);

    cout << "===============================================================\n";
    cout << "                    REPORTE DE PAGOS\n";
    cout << "===============================================================\n\n";

    cout << "Nombre Completo : " << nombreCompleto << endl;
    cout << "Identificacion  : " << identificacion << endl;
    cout << "Monto Solicitado: " << montoPrestamo << endl;

    if(prestamoAprobado)
    {
        cout << "Estado          : APROBADO\n";
    }
    else
    {
        cout << "Estado          : DENEGADO\n";
        pausa();
        return;
    }

    cout << "Plazo           : " << plazoMeses << " meses\n";
    cout << "Tasa Interes    : " << tasaAnual << "%\n";
    cout << "Cuota Mensual CRC: " << cuotaMensual << endl;

    cout << "\n";

   cout << left
     << setw(5)  << "Mes"
     << setw(15) << "Cuota"
     << setw(15) << "Interes"
     << setw(15) << "Amortizacion"
     << setw(15) << "Saldo"
     << endl;

    cout << "-----------------------------------------------------------------------\n";

    double saldo = montoPrestamo;
    double tasaMensual = (tasaAnual / 100.0) / 12.0;


    for(int mes = 1; mes <= plazoMeses; mes++)
    {
        double interes = saldo * tasaMensual;
        double amortizacion = cuotaMensual - interes;

        saldo = saldo - amortizacion;

        if(mes == plazoMeses)
        {
            saldo = 0;
        }
     cout << left
     << setw(5)  << mes
     << setw(15) << cuotaMensual
     << setw(15) << interes
     << setw(15) << amortizacion
     << setw(15) << saldo
     << endl;
    }

    pausa();
}

//===================== MENU =====================//

void menu()
{
    int opcion;

    do
    {
        limpiar();

        cout << "=================================================\n";
        cout << "              BANCO BANKEST\n";
        cout << "      Sistema de Gestion de Prestamos\n";
        cout << "=================================================\n\n";

        cout << "1. Datos del solicitante\n";
        cout << "2. Solicitar prestamo\n";
        cout << "3. Realizar estudio\n";
        cout << "4. Reporte de pagos\n";
        cout << "5. Salir del programa\n";

        cout << "\nSeleccione una opcion: ";
        cin >> opcion;

        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');

            opcion = 0;
        }

        switch(opcion)
        {
            case 1:
                datosSolicitante();
                break;

            case 2:
                solicitarPrestamo();
                break;

            case 3:
                realizarEstudio();
                break;

            case 4:
                reportePagos();
                break;

            case 5:
                limpiar();
                cout << "Gracias por utilizar BANKEST\n";
                break;

            default:
                cout << "\nOpcion invalida, vuelva a intentarlo\n";
                pausa();
        }

    }while(opcion != 5);
}

//===================== MAIN =====================//

int main()
{
    if(login())
    {
        menu();
    }

    return 0;
}
