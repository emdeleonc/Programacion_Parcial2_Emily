#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

double calcularSubtotal(int cantidad, double precio){
    return cantidad*precio;
}

double calcularDescuento(double subtotal, int tipoPago){
    double descuento=0;
    if (subtotal>=500){
        descuento+=subtotal*0.05;
    }
    if (tipoPago==1 && subtotal>=300){
        descuento+=subtotal*0.02;
    }
    return descuento;
}

double calcularTotal(double subtotal, double descuento) {
    return subtotal-descuento;
}

void mostrarMenu(){
    cout<<"\n Sistema de venta\n";
    cout<<"1. Registrar una venta\n";
    cout<<"2. Mostrar todas las ventas\n";
    cout<<"3. Generar reporte general\n";
    cout<<"4. Buscar ventas por monto\n";
    cout<<"5. Borrar todos los registros\n";
    cout<<"6. Salir\n";
    cout<<"Seleccione una opcion: ";
}

void registrarVenta(){
    ofstream archivo("ventas.txt", ios::app);

    string cliente, producto, pagoTexto;
    int cantidad, tipoPago;
    double precio, subtotal, descuento, total;
    cin.ignore();

    cout<<"\nNombre del cliente: ";
    getline(cin, cliente);
    cout<<"Nombre del producto: ";
    getline(cin, producto);

    while(true){
        cout<<"Cantidad: ";
        cin>>cantidad;

        if(cantidad > 0)
            break;
        cout<<"Cantidad invalida, ingrese otro valor\n";
    }

    while (true){
        cout<<"Precio unitario: Q";
        cin>>precio;

        if (precio > 0)
            break;
        cout<<"Cantidad invalida, ingrese otro valor\n";
    }

    while(true){
        cout<<"\nTipo de pago:\n";
        cout<<"1. Efectivo\n";
        cout<<"2. Tarjeta\n";
        cout<<"3. Transferencia\n";
        cout<<"Seleccione opcion: ";
        cin>>tipoPago;

        if(tipoPago>=1 && tipoPago<=3)
            break;

        cout<<"Cantidad invalida, ingrese otro valor\n";
        continue;
    }

    switch(tipoPago){
        case 1:
            pagoTexto="Efectivo";
            break;
        case 2:
            pagoTexto="Tarjeta";
            break;
        case 3:
            pagoTexto="Transferencia";
            break;
    }

    subtotal=calcularSubtotal(cantidad, precio);
    descuento=calcularDescuento(subtotal, tipoPago);
    total=calcularTotal(subtotal, descuento);

    archivo<<cliente<<"|"<<producto<<"|"<<cantidad<<"|"<<precio<<"|"<<pagoTexto<<"|"<<subtotal<<"|"<<descuento<<"|"<<total<<endl;

    archivo.close();

    cout<<"\nVenta registrada\n";
    cout<<"Total a pagar: Q"<<fixed<<setprecision(2)<<total<<endl;
}

void mostrarVentas(){
    ifstream archivo("ventas.txt");

    if(!archivo){
        cout<<"\nNo hay ventas registradas.\n";
        return;
    }

    string cliente, producto, pago;
    int cantidad;
    double precio, subtotal, descuento, total;

    cout << "\nVentas totales\n";

    while(getline(archivo, cliente,'|')){
        getline(archivo, producto,'|');
        archivo>>cantidad;
        archivo.ignore();

        archivo>>precio;
        archivo.ignore();

        getline(archivo,pago,'|');
        archivo>>subtotal;
        archivo.ignore();

        archivo>>descuento;
        archivo.ignore();

        archivo>>total;
        archivo.ignore();

        cout<<"\nCliente: "<<cliente;
        cout<<"\nProducto: "<<producto;
        cout<<"\nCantidad: "<<cantidad;
        cout<<"\nPrecio: Q"<<fixed<<setprecision(2)<<precio;
        cout<<"\nPago: "<<pago;
        cout<<"\nSubtotal: Q"<<fixed<<setprecision(2)<<subtotal;
        cout<<"\nDescuento: Q"<<fixed<<setprecision(2)<<descuento;
        cout<<"\nTotal: Q"<<fixed<<setprecision(2)<<total<<endl;
    }

    archivo.close();
}

void reporteGeneral() {
    ifstream archivo("ventas.txt");

    if(!archivo){
        cout<<"\nNo hay ventas registradas.\n";
        return;
    }

    string cliente, producto, pago;
    int cantidad;
    double precio, subtotal, descuento, total;

    int totalVentas=0;
    int efectivo=0, tarjeta=0, transferencia=0;
    int conDescuento=0;
    double sumaVentas=0;

    while(getline(archivo, cliente,'|')){
        getline(archivo, producto,'|');
        archivo>>cantidad;
        archivo.ignore();

        archivo>>precio;
        archivo.ignore();

        getline(archivo, pago,'|');

        archivo>>subtotal;
        archivo.ignore();

        archivo>>descuento;
        archivo.ignore();

        archivo>>total;
        archivo.ignore();

        totalVentas++;
        sumaVentas+=total;

        if(pago=="Efectivo")
            efectivo++;
        else if(pago=="Tarjeta")
            tarjeta++;
        else if(pago=="Transferencia")
            transferencia++;

        if(descuento > 0)
            conDescuento++;
    }

    archivo.close();

    cout<<"\nReporte general\n";
    cout<<"Total ventas registradas: "<<totalVentas<<endl;
    cout<<"Suma total vendida: Q"<<fixed<<setprecision(2)<<sumaVentas<<endl;

    if(totalVentas>0)
        cout<<"Promedio de venta: Q"<<fixed<<setprecision(2)<<sumaVentas/totalVentas<<endl;

    cout<<"Ventas en efectivo: "<<efectivo<<endl;
    cout<<"Ventas con tarjeta: "<<tarjeta<<endl;
    cout<<"Ventas por transferencia: "<<transferencia<<endl;
    cout<<"Ventas con descuento: "<<conDescuento<<endl;
}

void buscarPorMonto(){
    ifstream archivo("ventas.txt");

    if(!archivo){
        cout<<"\nNo hay ventas registradas.\n";
        return;
    }

    double montoBuscado;
    cout<<"\nMostrar ventas >= a Q";
    cin>>montoBuscado;

    string cliente, producto, pago;
    int cantidad;
    double precio, subtotal, descuento, total;

    cout<<"\nTotales\n";

    while(getline(archivo, cliente,'|')){
        getline(archivo, producto,'|');
        archivo>>cantidad;
        archivo.ignore();

        archivo>>precio;
        archivo.ignore();

        getline(archivo, pago,'|');
        archivo>>subtotal;
        archivo.ignore();

        archivo>>descuento;
        archivo.ignore();

        archivo>>total;
        archivo.ignore();

        if(total>=montoBuscado){
            cout<<"\nCliente: "<<cliente;
            cout<<"\nProducto: "<<producto;
            cout<<"\nTotal: Q"<<fixed<<setprecision(2)<<total<<endl;
        }
    }

    archivo.close();
}

void borrarRegistros(){
    ofstream archivo("ventas.txt");

    if(!archivo){
        cout<<"\nError al borrar registros\n";
        return;
    }

    archivo.close();
    cout<<"\nTodos los registros fueron eliminados\n";
}

int main(){
    int opcion;
    cout<<"Desarrollado por: Emily de León"<<endl;
    cout<<"9941-25-13659"<<endl;
    do{
        mostrarMenu();
        cin>>opcion;

        switch(opcion){
            case 1:
                registrarVenta();
                break;
            case 2:
                mostrarVentas();
                break;
            case 3:
                reporteGeneral();
                break;
            case 4:
                buscarPorMonto();
                break;
            case 5:
                borrarRegistros();
                break;
            case 6:
                cout<<"\nGracias por usar\n";
                break;
            default:
                cout<<"\nOpcion invalida\n";
        }

    }while(opcion != 6);
    return 0;
}
