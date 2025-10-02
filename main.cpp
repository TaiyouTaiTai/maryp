#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

struct Contacto {
    string nombre;
    string telefono;
    string correo;
};

// Guardar un contacto en el archivo
void guardarContacto(const Contacto &c) {
    ofstream archivo("agenda.txt", ios::app);
    if (archivo.is_open()) {
        archivo << c.nombre << "," << c.telefono << "," << c.correo << "\n";
        archivo.close();
        cout << "Contacto guardado exitosamente.\n";
    } else {
        cout << "Error al abrir el archivo.\n";
    }
}

// Leer y mostrar todos los contactos
void mostrarContactos() {
    ifstream archivo("agenda.txt");
    string linea;
    cout << "\n--- Lista de Contactos ---\n";
    if (archivo.is_open()) {
        while (getline(archivo, linea)) {
            cout << linea << endl;
        }
        archivo.close();
    } else {
        cout << "No hay contactos guardados.\n";
    }
    cout << "--------------------------\n";
}

// Buscar un contacto por nombre
void buscarContacto(const string &nombreBuscado) {
    ifstream archivo("agenda.txt");
    string linea;
    bool encontrado = false;
    if (archivo.is_open()) {
        while (getline(archivo, linea)) {
            if (linea.find(nombreBuscado) != string::npos) {
                cout << "Encontrado: " << linea << endl;
                encontrado = true;
            }
        }
        archivo.close();
    }
    if (!encontrado) {
        cout << "Contacto no encontrado.\n";
    }
}

// Menú principal
int main() {
    int opcion;
    do {
        cout << "\n===== AGENDA DE CONTACTOS =====\n";
        cout << "1. Agregar contacto\n";
        cout << "2. Mostrar todos los contactos\n";
        cout << "3. Buscar contacto\n";
        cout << "4. Salir\n";
        cout << "Elige una opcion: ";
        cin >> opcion;
        cin.ignore();

        if (opcion == 1) {
            Contacto nuevo;
            cout << "Nombre: ";
            getline(cin, nuevo.nombre);
            cout << "Telefono: ";
            getline(cin, nuevo.telefono);
            cout << "Correo: ";
            getline(cin, nuevo.correo);
            guardarContacto(nuevo);
        }
        else if (opcion == 2) {
            mostrarContactos();
        }
        else if (opcion == 3) {
            string nombreBuscado;
            cout << "Ingresa el nombre a buscar: ";
            getline(cin, nombreBuscado);
            buscarContacto(nombreBuscado);
        }
        else if (opcion == 4) {
            cout << "Saliendo de la agenda...\n";
        }
        else {
            cout << "Opcion no valida.\n";
        }
    } while (opcion != 4);

    return 0;
}

