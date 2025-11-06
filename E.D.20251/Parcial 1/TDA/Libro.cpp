/*Ejercicio 2 TDA “Libro Academico”
Miguel Caiza*/

#include <iostream>
#include <string>
#include <cstdio> 

class Book {
private:
    std::string title;
    std::string author;
    int year;
    float price;

public:
    // Constructor
    Book() {
        title = "";
        author = "";
        year = 0;
        price = 0;
    }

    // Crear libro (Pre: año > 0, precio >= 0)
    void createBook() {
        while (true) {
            std::cout << "Ingrese el titulo: ";
            std::getline(std::cin, title);
            if (title.empty()) {
                std::cout << "El titulo no puede estar vacio.\n";
                continue;
            }
            break;
        }

        while (true) {
            std::cout << "Ingrese el autor: ";
            std::getline(std::cin, author);
            if (author.empty()) {
                std::cout << "El autor no puede estar vacio.\n";
                continue;
            }
            break;
        }

        while (true) {
            std::cout << "Ingrese el anio: ";
            std::cin >> year;
            if (year <= 0) {
                std::cout << "El anio debe ser mayor a cero.\n";
                continue;
            }
            break;
        }

        while (true) {
            std::cout << "Ingrese el precio: ";
            std::cin >> price;
            if (price < 0) {
                std::cout << "El precio debe ser positivo.\n";
                continue;
            }
            break;
        }
        std::cin.ignore(); // limpiar buffer

        // Post: el objeto conserva coherencia
        // Invariantes: titulo y autor no vacíos, precio positivo
    }

    // Mostrar libro en formato de tabla
    void displayBook(int index) const {
        std::printf("%-4d %-25s %-25s %-6d $%.2f\n", // Formato alineado para tabla
               index + 1,
               title.c_str(),
               author.c_str(),
               year,
               price);
    }

    // Modificar precio (Pre: nuevo precio > 0)
    void modifyPrice() {
        float newPrice;
        while (true) {
            std::cout << "Ingrese el nuevo precio para \"" << title << "\": $";
            std::cin >> newPrice;
            if (newPrice < 0) {
                std::cout << "El precio debe ser positivo.\n";
                continue;
            }
            price = newPrice;
            break;
        }
        std::cin.ignore();
    }

    // Getters
    float getPrice() const { return price; }
    std::string getTitle() const { return title; }
};

// Mostrar todos los libros en tabla
void showBooks(Book books[], int count) {
    if (count == 0) {
        std::cout << "\nNo hay libros registrados.\n";
        return;
    }

    std::cout << "\n--- LISTA DE LIBROS ---\n";
    std::printf("%-4s %-25s %-25s %-6s %s\n", "No.", "Titulo", "Autor", "Anio", "Precio");
    std::cout << std::string(70, '-') << std::endl;

    for (int i = 0; i < count; i++) {
        books[i].displayBook(i);
    }

    std::cout << std::string(70, '-') << std::endl;
}

// Actualizar precio de un libro (mostrando lista)
void updatePrice(Book books[], int count) {
    if (count == 0) {
        std::cout << "\nNo hay libros registrados.\n";
        return;
    }

    showBooks(books, count);

    int choice;
    while (true) {
        std::cout << "Ingrese el numero del libro que desea actualizar: ";
        std::cin >> choice;
        if (choice < 1 || choice > count) {
            std::cout << "Numero invalido. Intente nuevamente.\n";
            continue;
        }
        break;
    }
    std::cin.ignore();

    books[choice - 1].modifyPrice();
    std::cout << "Precio actualizado correctamente.\n";
}

// Mostrar el libro con el precio más alto
void showMostExpensive(Book books[], int count) {
    if (count == 0) {
        std::cout << "\nNo hay libros registrados.\n";
        return;
    }

    int index = 0;
    float maxPrice = books[0].getPrice();

    for (int i = 1; i < count; i++) {
        if (books[i].getPrice() > maxPrice) {
            maxPrice = books[i].getPrice();
            index = i;
        }
    }

    std::cout << "\nEl libro con el precio mas alto es:\n";
    std::cout << "-------------------------------------------\n";
    books[index].displayBook(index);
    std::cout << "-------------------------------------------\n";
}

// Programa principal
int main() {
    Book books[3];
    int count = 0;
    int option;

    do {
        std::cout << "\n===== MENU BIBLIOTECA UNIVERSITARIA =====\n";
        std::cout << "1. Registrar nuevo libro\n";
        std::cout << "2. Mostrar todos los libros\n";
        std::cout << "3. Actualizar precio de un libro\n";
        std::cout << "4. Mostrar libro con el precio mas alto\n";
        std::cout << "5. Salir\n";
        std::cout << "Seleccione una opcion: ";
        std::cin >> option;
        std::cin.ignore(); // limpiar buffer

        switch (option) {
            case 1:
                if (count < 3) {
                    std::cout << "\n--- Registro de libro ---\n";
                    books[count].createBook();
                    count++;
                    std::cout << "Libro registrado correctamente.\n";
                } else {
                    std::cout << "Ya se han registrado los tres libros requeridos.\n";
                }
                break;

            case 2:
                showBooks(books, count);
                break;

            case 3:
                updatePrice(books, count);
                break;

            case 4:
                showMostExpensive(books, count);
                break;

            case 5:
                std::cout << "Saliendo del programa...\n";
                break;

            default:
                std::cout << "Opcion invalida. Intente nuevamente.\n";
                break;
        }
    } while (option != 5);

    return 0;
}
