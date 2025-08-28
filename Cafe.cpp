//
// Created by lenovo on 20/08/2025.
//
#include "Cafe.h"
#include <iomanip>



void mostrarCartaProductos()
{
    cout << "\n--- Carta de productos ---\n";
    cout << "1. Tinto       $" << PRECIO_TINTO << "\n";
    cout << "2. Cappuccino  $" << PRECIO_CAPPUCCINO << "\n";
    cout << "3. Pandebono   $" << PRECIO_PANDEBONO << "\n";
    cout << "4. Sandwich    $" << PRECIO_SANDWICH << "\n";
    cout << "5. Chocolate   $" << PRECIO_CHOCOLATE << "\n";
}

int leerCodigoProducto()
{
    cout << "Ingrese el codigo del producto (1-5): ";
    int codigo;
    cin >> codigo;
    while (codigo < 1 || codigo > 5)
    {
        cout << "Codigo inválido. Intente de nuevo (1-5): ";
        cin.clear();
        cin.ignore(10000, '\n');
        cin >> codigo;
    }
    return codigo;
}

int leerCantidadProducto()
{
    cout << "Ingrese la cantidad (1-20): ";
    int cantidad;
    cin >> cantidad;
    while (cantidad < 1 || cantidad > 20)
    {
        cout << "Cantidad invalida. Intente de nuevo (1-20): ";
        cin.clear();
        cin.ignore(10000, '\n');
        cin >> cantidad;
    }
    return cantidad;
}

int obtenerPrecioPorCodigo(int codigoProducto)
{
    switch (codigoProducto)
    {
    case 1:
        {
            return PRECIO_TINTO;
        }
    case 2:
        {
            return PRECIO_CAPPUCCINO;
        }
    case 3:
        {
            return PRECIO_PANDEBONO;
        }
    case 4:
        {
            return PRECIO_SANDWICH;
        }
    case 5:
        {
        return PRECIO_CHOCOLATE;
        }
    default:
        {
            return 0;
        }
    }
}

string obtenerNombreProducto(int codigoProducto)
{
    switch (codigoProducto)
    {
    case 1:
        {
            return "Tinto";
        }
    case 2:
        {
            return "Cappuccino";
        }
    case 3:
        {
            return "Pandebono";
        }
    case 4:
        {
            return "Sándwich";
        }
    case 5:
        {
        return "Chocolate";
        }
    default:
        {
            return "Desconocido";
        }
    }
}

void registrarProducto(int codigos[], int cantidades[], int& cantidadItemsRegistrados)
{
    if (cantidadItemsRegistrados >= MAX_ITEMS)
    {
        cout << "No es posible registrar más ítems en el pedido.\n";
        return;
    }
    mostrarCartaProductos();
    int codigo = leerCodigoProducto();
    int cantidad = leerCantidadProducto();

    for (int i = 0; i < cantidadItemsRegistrados; i++)
    {
        if (codigos[i] == codigo)
        {
            cantidades[i] += cantidad;
            cout << "Producto actualizado: " << obtenerNombreProducto(codigo)
                << " x" << cantidades[i] << " (cantidad acumulada)\n\n";
            return;
        }
    }

    codigos[cantidadItemsRegistrados] = codigo;
    cantidades[cantidadItemsRegistrados] = cantidad;
    cantidadItemsRegistrados++;

    cout << "Producto agregado: " << obtenerNombreProducto(codigo)
        << " x" << cantidad << "\n\n";
}

double calcularSubtotalPedido(const int codigos[], const int cantidades[], int cantidadItemsRegistrados)
{
    double subtotal = 0.0;
    for (int i = 0; i < cantidadItemsRegistrados; i++)
    {
        int precioUnitario = obtenerPrecioPorCodigo(codigos[i]);
        subtotal += precioUnitario * cantidades[i];
    }
    return subtotal;
}
int leerTipoUsuario() {
    cout << "Tipo de usuario (1=Estudiante, 2=Profesor, 3=Personal, 4=Visitante): ";
    int tipo;
    cin >> tipo;
    while (tipo < 1 || tipo > 4) {
        cout << "Opción inválida. Intente de nuevo (1-4): ";
        cin.clear();
        cin.ignore(10000, '\n');
        cin >> tipo;
    }
    return tipo;
}

double obtenerPorcentajeDescuento(int tipoUsuario)
{
    if (tipoUsuario == 1)
    {
        return DESCUENTO_ESTUDIANTE;
    }
    if (tipoUsuario == 2)
    {
        return DESCUENTO_PROFESOR;
    }
    if (tipoUsuario == 3)
    {
        return DESCUENTO_VISITANTE;
    }

    if (tipoUsuario == 4)
    {
        return DESCUENTO_TRABAJADORES;
    }
}

double calcularTotal(double subtotal, double porcentajeDescuento)
{
    return subtotal * (1.0 - porcentajeDescuento);
}

void mostrarResumenPedido(const int codigos[], const int cantidades[], int cantidadItemsRegistrados,
                          double porcentajeDescuento)
{
    cout << "\n===== Resumen del Pedido =====\n";
    double subtotal = 0.0;
    for (int i = 0; i < cantidadItemsRegistrados; i++)
    {
        string nombre = obtenerNombreProducto(codigos[i]);
        int precio = obtenerPrecioPorCodigo(codigos[i]);
        double parcial = precio * cantidades[i];
        subtotal += parcial;
        cout << "- " << nombre << " x" << cantidades[i] << " = $" << parcial << "\n";
    }
    cout << "Subtotal: $" << subtotal << "\n";
    cout << "Descuento aplicado: " << (porcentajeDescuento * 100) << "%\n";
}

void prediligenciarProductosDemo(int codigos[], int cantidades[], int & cantidadItemsRegistrados)
{
    // Limpiar pedido actual si existe
    cantidadItemsRegistrados = 0;

    // Añadir productos de ejemplo
    codigos[0] = 1;  // Tinto
    cantidades[0] = 2;

    codigos[1] = 3;  // Pandebono
    cantidades[1] = 3;

    codigos[2] = 4;  // Sandwich
    cantidades[2] = 1;

    codigos[3] = 2;
    cantidades[3] = 6;

    codigos[4] = 5;
    cantidades[4] = 4;

    cantidadItemsRegistrados = 5;

    cout << "\nSe han cargado productos de ejemplo en el pedido:\n";
    cout << "- 2 Tintos\n";
    cout << "- 3 Pandebonos\n";
    cout << "- 1 Sándwich\n\n";
    cout << " -4 capuchino\n";
    cout << "- 5 chocolate\n";
}


void eliminarProducto(int codigos[], int cantidades[], int& cantidadItemsRegistrados) {
    if (cantidadItemsRegistrados == 0) {
        cout << "No hay productos en el pedido para eliminar.\n";
        return;
    }


    cout << "\n=== Productos en el pedido ===\n";
    for (int i = 0; i < cantidadItemsRegistrados; i++) {
        cout << i+1 << ". " << obtenerNombreProducto(codigos[i])
             << " x" << cantidades[i] << "\n";
    }

    cout << "Seleccione el número del producto a eliminar (1-" << cantidadItemsRegistrados << "): ";
    int opcion;
    cin >> opcion;

    while (opcion < 1 || opcion > cantidadItemsRegistrados) {
        cout << "Opción inválida. Intente de nuevo: ";
        cin.clear();
        cin.ignore(10000, '\n');
        cin >> opcion;
    }

    int indice = opcion - 1;
    string nombreEliminado = obtenerNombreProducto(codigos[indice]);


    for (int i = indice; i < cantidadItemsRegistrados - 1; i++) {
        codigos[i] = codigos[i + 1];
        cantidades[i] = cantidades[i + 1];
    }

    cantidadItemsRegistrados--;
    cout << "Producto eliminado: " << nombreEliminado << "\n";
}


bool validarPreciosPositivos() {
    if (PRECIO_TINTO <= 0 || PRECIO_CAPPUCCINO <= 0 || PRECIO_PANDEBONO <= 0 ||
        PRECIO_SANDWICH <= 0 || PRECIO_CHOCOLATE <= 0) {
        cout << "️ Advertencia: Hay precios no válidos en el sistema\n";
        return false;
    }
    return true;
}


void obtenerProductoMasCaro(const int codigos[], const int cantidades[], int cantidadItemsRegistrados) {
    if (cantidadItemsRegistrados == 0) {
        cout << "No hay productos en el pedido.\n";
        return;
    }

    double precioMaximo = 0;
    int indiceMasCaro = 0;
    string nombreMasCaro;

    for (int i = 0; i < cantidadItemsRegistrados; i++) {
        int precioUnitario = obtenerPrecioPorCodigo(codigos[i]);
        double precioTotal = precioUnitario * cantidades[i];

        if (precioTotal > precioMaximo) {
            precioMaximo = precioTotal;
            indiceMasCaro = i;
            nombreMasCaro = obtenerNombreProducto(codigos[i]);
        }
    }

    cout << "\n=== Producto más caro del pedido ===\n";
    cout << "- " << nombreMasCaro << " x" << cantidades[indiceMasCaro]
         << " = $";


    if (precioMaximo == (int)precioMaximo) {
        cout << precioMaximo << ".00\n";
    } else {

        int parteEntera = (int)precioMaximo;
        double decimales = precioMaximo - parteEntera;
        int centavos = (int)(decimales * 100 + 0.5);

        cout << parteEntera << ".";
        if (centavos < 10) {
            cout << "0" << centavos;
        } else {
            cout << centavos;
        }
        cout << "\n";
    }
}



