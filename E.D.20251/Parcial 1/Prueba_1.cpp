#include <iostream> 
#include <cctype>
#include <string>
using namespace std;

typedef string Data;

class Student{
    private:
    Data studentName;
    Data studentCode;
    public:

    Student(){};

    Student(Data name, Data code){
        studentName = name;
        studentCode  = code;
    };

    ~Student(){};

    bool operator==(const Student& student ) const{
        return(studentName == student.studentName && studentCode == student.studentCode);
    };
    
    friend ostream& operator<<(ostream& os, Student s){
        os << "Nombre: " << s.studentName << "| ID: " << s.studentCode;
        return os;
    };

    bool validate(){
        if(studentName.empty()){
            return false;
        }
        if(studentCode.size()!= 4 ){
            return false;
        };

        if(!isalpha(studentCode[0])){
            return false;
        };

        for(int i = 1; i < 4; i++){
            if (!isdigit(studentCode[i])){
                return false;
            };
        };

        return true;
    };

    void addData(){
        cout << "Ingrese el nombre del estudiante: " << endl;
        getline(cin,studentName);
        cout << "Ingrese el ID del estudiante: " << endl;
        getline(cin, studentCode);
    };
};

template <typename T>
class List{
    private:
    T elements[100];
    int index;
    public:
    List(){
        index = 0;
    }

    ~List(){
    }

    void addElement(const T& element){
        if (index < 100){
            elements[index++] = element;
        } else {
        cout << "Lista llena " << endl;
        };
    };

    void showElement() const {
        if (index == 0) {
            cout << "La lista está vacía.\n";
            return;
        }
        for (int i = 0; i < index; i++)
            cout << elements[i] << endl;
    };

    void eliminateElement(int num) {
        if (num < 0 || num >= index){
            cout << "Indice fuera de rango" << endl;
            return;
        } else {
            for (int i = num; i < index-1; i++){
                elements[i] = elements[i+1];
            };
            index--;
        }
    };

    int getIndex() const {return index; };
};

int main(){
    List <Student> list;

    Student student1 ("Ana","E001");
    Student student2 ("Luis","E002");

    if (student1.validate()){
        list.addElement(student1);
    };

    if (student2.validate()) {
        list.addElement(student2);
    };
    
    cout << "------Lista de Estudiantes------"<<endl;
    list.showElement();

    cout << "Verificando si los estudates son similares" << endl;

    if(student1 == student2 ){

        cout<<"Estudiantes identicos, lista con duplicados." << endl;

    } else {

        cout << "No se encontraron duplicados en la lista. " << endl;
    }

    cout << "-----Eliminando Un estudiante------" << endl;
    list.eliminateElement(1);

    cout << "-----Lista despues de la eliminacion-----" << endl;
    list.showElement();

    return 0;
};