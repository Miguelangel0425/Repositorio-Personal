/*Ejercicio 4 TDA “Alumno Universitario”
Miguel Caiza*/

#include <iostream>
#include <string>
#include <cstdio> 
class Student {
private:
    std::string name;
    int age;
    int id;
    std::string career;

public:
    // Constructor
    Student() : name(""), age(0), id(0), career("") {}

    // Crear alumno (Pre: edad > 0, id > 0)
    void createStudent() {
        std::cin.ignore(); // limpiar buffer antes de getline
        while (true) {
            std::cout << "Ingrese el nombre del alumno: ";
            std::getline(std::cin, name);
            if (name.empty()) {
                std::cout << "El nombre no puede estar vacio.\n";
                continue;
            }
            break;
        }

        while (true) {
            std::cout << "Ingrese la edad del alumno: ";
            std::cin >> age;
            if (age <= 0) {
                std::cout << "La edad debe ser mayor a cero.\n";
                continue;
            }
            break;
        }

        while (true) {
            std::cout << "Ingrese la cedula del alumno: ";
            std::cin >> id;
            if (id <= 0) {
                std::cout << "La cedula debe ser mayor a cero.\n";
                continue;
            }
            break;
        }

        std::cin.ignore(); // limpiar buffer antes de getline
        while (true) {
            std::cout << "Ingrese la carrera del alumno: ";
            std::getline(std::cin, career);
            if (career.empty()) {
                std::cout << "La carrera no puede estar vacia.\n";
                continue;
            }
            break;
        }
    }

    // Mostrar alumno en formato de tabla
    void displayStudent(int index) const {
        std::printf("%-4d %-25s %-6d %-10d %s\n",
                    index + 1, name.c_str(), age, id, career.c_str());
    }

    // Modificar edad (Pre: nueva edad > 0)
    void modifyAge() {
        int newAge;
        while (true) {
            std::cout << "Ingrese la nueva edad para \"" << name << "\": ";
            std::cin >> newAge;
            if (newAge <= 0) {
                std::cout << "La edad debe ser mayor a cero.\n";
                continue;
            }
            age = newAge;
            break;
        }
        std::cin.ignore();
    }

    // Getters
    int getId() const { return id; }
    std::string getName() const { return name; }
    int getAge() const { return age; }
    std::string getCareer() const { return career; }
};

// Mostrar todos los alumnos en tabla
void showStudents(Student students[], int count) {
    if (count == 0) {
        std::cout << "\nNo hay alumnos registrados.\n";
        return;
    }

    std::cout << "\n--- LISTA DE ALUMNOS ---\n";
    std::printf("%-4s %-25s %-6s %-10s %s\n", "No.", "Nombre", "Edad", "Cedula", "Carrera");
    std::cout << std::string(70, '-') << std::endl;

    for (int i = 0; i < count; i++) {
        students[i].displayStudent(i);
    }

    std::cout << std::string(70, '-') << std::endl;
}

// Actualizar edad de un alumno
void updateAge(Student students[], int count) {
    if (count == 0) {
        std::cout << "\nNo hay alumnos registrados.\n";
        return;
    }

    showStudents(students, count);

    int choice;
    while (true) {
        std::cout << "Ingrese el numero del alumno que desea actualizar: ";
        std::cin >> choice;
        if (choice < 1 || choice > count) {
            std::cout << "Opcion invalida. Intente nuevamente.\n";
            continue;
        }
        break;
    }

    students[choice - 1].modifyAge();
    std::cout << "Edad actualizada correctamente.\n";
}


int main() {

    Student* students = new Student[3]; 
    int count = 0;
    int option;

    do {
        std::cout << "\n--- MENU DE ALUMNOS ---\n";
        std::cout << "1. Agregar alumno\n";
        std::cout << "2. Mostrar alumnos\n";
        std::cout << "3. Actualizar edad de un alumno\n";
        std::cout << "4. Salir\n";
        std::cout << "Seleccione una opcion: ";
        std::cin >> option;

        switch (option) {
            case 1:
                if (count < 3) {
                    students[count].createStudent();
                    count++;
                    std::cout << "Alumno agregado correctamente.\n";
                } else {
                    std::cout << "Capacidad maxima de alumnos alcanzada.\n";
                }
                break;
            case 2:
                showStudents(students, count);
                break;
            case 3:
                updateAge(students, count);
                break;
            case 4:
                std::cout << "Saliendo del programa.\n";
                break;
            default:
                std::cout << "Opcion invalida. Intente nuevamente.\n";
        }

    } while (option != 4);

    delete[] students;
    return 0;
}
